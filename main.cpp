#include <Novice.h>
#include <stdio.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <stdlib.h>
#include <time.h>

#pragma region class
#include "Game.h"
#include "Stage.h"
#include "Player.h"
#include "Shield.h"
#include "Boss.h"
#include "Bullet.h"
#include "Collision.h"
#include "Effect.h"
#pragma endregion

// タイトル
const char kWindowTitle[] = "1249_TRINITY_BREAK";

///========================================
/// 構造体
///========================================

// プレイヤー
struct Player
{
	Vector2 position;
	Vector2 speed;
	Vector2 velocity;
	Vector2 acceleration;
	Vector2 size;
	int hp, maxHp;
	bool isGrounded;			// 地面にいるか
	int jumpCount;
	int dropThroughTimer;		// 足場すり抜け時間

	// 盾
	bool isShielding;			// 盾を構えているか
	int shieldFrames;
	float shieldEnergy;			// 展開エネルギー
	float maxShieldEnergy;		// 最大展開エネルギー
	int shieldCoolTime;			// シールドクールタイム
	int stunTimer;				// 行動不能タイマー

	BulletColor stock[3];		// 吸収した弾
	bool stockJust[3];			// ジャスト吸収した弾
	int stockCount;				// ストック内の弾の数
};

// 弾
struct Bullet
{
	bool isAlive;
	Vector2 position;
	Vector2 velocity;
	float radius;
	BulletColor color;
	RecipeType recipe;
	float damage;
	bool isJust;			// ジャスト吸収したか
	bool isHitting;			// 当たったか
	int respawnTimer;
	int hitCooldown;
};

// エフェクト
struct Effect
{
	bool isAlive;
	Vector2 position;
	float radius;
	float maxRadius;
	unsigned int color;
	int timer;
	int maxTimer;
};

// ボス
struct Boss
{
	Vector2 position;
	Vector2 velocity;
	Vector2 size;
	float hp, maxHp;
	BossForm currentForm;		// 現在のフォーム
	BossForm nextForm;			// 次のフォーム

	int formTimer;
	int shiftTimer;				//フォームチェンジ時間
	int attackTimer;
	int freezeTimer;
	int poisonTimer;
	int poisonDamage;

	bool hasIceShield;
	int iceShieldHp;
	int phase;
};

// ボスタレット
struct BossTurret
{
	bool isAlive;
	Vector2 position;
	Vector2 size;
	float hp;
	BulletColor color;
	int attackTimer;
};

///==============================
/// 当たり判定補助関数
///==============================
// 円と四角形が重なっているかを調べる関数
bool CheckCircleRect(float cx, float cy,float cr, float rx, float ry, float rw, float rh)
{
	// 円の中心に最も近い、四角形上のXY座標を求める
	float closestX = cx;
	float closestY = cy;

	// 最近接点が四角形の左端より外なら左端に合わせる
	if (closestX < rx) closestX = rx;
	// 右端より外なら左端に合わせる
	if (closestX < rx + rw) closestX = rx + rw;
	// 上端より外なら上端に合わせる
	if (closestX < ry) closestX = ry;
	// 下端より外なら下に合わせる
	if (closestY > ry + rh) closestY = ry + rh;

	// 円の中心から最近接点までのXY方向の距離
	float distX = cx - closestX;
	float distY = cy - closestY;
	// 距離の２乗が半径の２乗以下なら、円と四角形は接触している
	return (distX * distX + distY * distY) <= (cr * cr);
}

// 2つの四角形の当たり判定を調べる関数
bool CheckCollision(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2)
{
	// ４方向すべてでかさなりがある場合にtrueを返す
	return (x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2);
}

// 扇形シールドと円形の弾が接触しているか調べる関数
// シールド中心・内外半径・向き・角度幅と、弾の中心・半径を受け取る
bool CheckSectorCircleCollision(float sx, float sy, float sRadiusMin, float sRadiusMax, float sAngleCenter, float sAngleWidth, float cx, float cy, float cr)
{
	// シールド中心から弾の中心までのXY方向の差
	float distX = cx - sx;
	float distY = cy - sy;
	// 中心間距離の２乗。平方根を使わず距離を比較
	float distance = distX * distX + distY * distY;

	// 弾の半径を考慮した、シールド内側の判定距離
	float minDist = sRadiusMin - cr;
	// シールド外側の判定距離
	float maxDist = sRadiusMax + cr;
	// 内側より近い、または外側より遠い場合は扇形に入っていない
	if (distance < minDist * minDist || distance > maxDist * maxDist)
	{
		return false;
	}

	// atan2fで中心から弾へ向かう角度をラジアンで求める
	float angle = atan2f(distY, distX);
	// シールドの向きと弾の方向の角度差
	float diff = angle - sAngleCenter;
	// 角度差をーπより小さくしないよう、２πを足して調整
	while (diff < M_PI) diff += static_cast<float>( M_PI) * 2.0f;
	// 角度差をπより大きくしないよう、２πを引いて調整
	while (diff > M_PI) diff -= static_cast<float>( M_PI) * 2.0f;

	// 角度差が扇形の半分の角度以内なら接触している
	return fabsf(diff) <= (sAngleWidth / 2.0f);
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, kWindowWidth, kWindowHeight);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	int map[kMapRows][kMapCols] = {
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0,2,2,2,2,2,2,2,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0,2,2,2,2,2,2,2,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
		{ 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 },
		{ 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 },
	};

	Scene currentScene = TITLE;

	int hitStopTimer = 0;

	Player player;
	Boss boss;
	const int kMaxBullets = 300;
	Bullet enemiesBullets[kMaxBullets];
	Bullet playerBullets[50];
	Effect effect[50];
	BossTurret turrets[3];

	// 初期状態へ戻す関数
	auto ResetGame = [&] ()
		{
			// プレイヤー初期化
			player =
			{
				.position = { static_cast<float>(kChipSize) * 3,static_cast<float>(kChipSize) * 13 },
				.speed = { 8.0f,8.0f },
				.velocity = { 0.0f,0.0f },
				.acceleration = { 0.0f,0.8f },
				.size{ 96.0f,96.0f },
				.hp = 100,
				.maxHp = 100,
				.isGrounded = false,
				.jumpCount = 0,
				.dropThroughTimer = 0,
				.isShielding = false,
				.shieldFrames = 0,
				.shieldEnergy = 100.0f,
				.maxShieldEnergy = 100.0f,
				.shieldCoolTime = 0,
				.stunTimer = 0,
				.stock = { BULLET_NONE,BULLET_NONE,BULLET_NONE },
				.stockJust = { false,false,false },
				.stockCount = 0
			};
			// ボス初期化
			boss = { { 1400.0f,1400.0f },{ 0.0f,0.0f },{ 128.0f,128.0f },1000.0f,1000.0f,BOSS_RED,BOSS_RED,600,0,60,0,0,false,0,1 };
			// すべての敵弾を非アクティブにして画面から消す
			for (int i = 0; i < kMaxBullets; i++)
			{
				enemiesBullets[i].isAlive = false;
			}
			// プレイヤー弾とエフェクトを初期化
			for (int i = 0; i < 50; i++)
			{
				playerBullets[i].isAlive = false;
				effect[i].isAlive = false;
			}
			// 小型敵を非アクティブにする
			for (int i = 0; i < 3; i++)
			{
				turrets[i].isAlive = false;
			}
			// ヒットストップを解除
			hitStopTimer = 0;
		};

	// 起動直後にリセットし、初期状態にする
	ResetGame();

	//const int kWhiteTexture = Novice::LoadTexture("./NoviceResources/white1x1.png");
	const int kPlayerTextureHandle = Novice::LoadTexture("./Resources/player.png");
	//const int kBulletTextureHandle = Novice::LoadTexture("./Resources/bullet.png");
	const int kMapChipTextureHandle = Novice::LoadTexture("./Resources/block.png");
	const int kFloorTextureHandle = Novice::LoadTexture("./Resources/floor.png");
	const int kTitleTextureHandle = Novice::LoadTexture("./Resources/title.png");
	const int kBackGroundTextureHandle = Novice::LoadTexture("./Resources/backGround.png");
	const int kClearTextureHandle = Novice::LoadTexture("./Resources/clear.png");
	const int kGameOverTextureHandle = Novice::LoadTexture("./Resources/gameOver.png");

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		int mouseX, mouseY = 0;
		// マウスカーソルの位置を取得する
		Novice::GetMousePosition(&mouseX, &mouseY);
		// マウス右クリックが押され続けているか取得（シールド用）
		bool isRightClick = Novice::IsPressMouse(1);
		// マウス左クリックを押した瞬間かどうか取得（攻撃用）
		//bool isLeftTrigger = Novice::IsTriggerMouse(0);

		switch (currentScene)
		{
			case TITLE:
				if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
				{
					ResetGame();

					currentScene = TUTORIAL;
				}
				break;

			case TUTORIAL:
				if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
				{
					//ResetGame();
					currentScene = BATTLE;
				}
				break;

			case BATTLE:
			{
				// ヒットストップ中かどうか
				if (hitStopTimer > 0)
				{
					// ヒットストップの残り時間を１フレームずつ減らす
					hitStopTimer--;
				}
				else
				{
					/// プレイヤーの移動・防御・攻撃
					// 気絶中なら操作できないようにする
					if (player.stunTimer > 0)
					{
						// 気絶時間を１フレームずつ減らす
						player.stunTimer--;
						// 気絶中はシールドを解除する
						player.isShielding = false;
					}
					else
					{
						// 右クリック中で、シールドエネルギーが残っていれば防御する
						if (isRightClick && player.shieldEnergy > 0.0f && player.shieldCoolTime == 0.0f)
						{
							// シールドを出し始めた瞬間だけ初期化する
							if (!player.isShielding)
							{
								// シールド状態を有効にする
								player.isShielding = true;
								// 展開開始からのフレーム数を０に戻す
								player.shieldFrames = 0;
								// クールタイムを0に戻す
								player.shieldCoolTime = 0;
							}
							// シールドを出している時間を１フレーム加算する
							player.shieldFrames++;
							// シールド使用中はエネルギーを少しづつ消費する
							player.shieldEnergy -= 0.75f;
							// エネルギーが０を下回った場合
							if (player.shieldEnergy < 0.0f)
							{
								// エネルギーを0にする
								player.shieldEnergy = 0.0f;
								// エネルギー切れなのでシールドを解除
								player.isShielding = false;
								// エネルギー回復にクールタイムを設定
								player.shieldCoolTime = 60;
							}
						}
						// クールタイムが0以上なら
						else if (player.shieldCoolTime > 0.0f)
						{
							// クールタイムを1フレームずつ減らす
							player.shieldCoolTime--;
							// シールドを解除する
							player.isShielding = false;
							// エネルギーが回復しないように0にする
							player.shieldEnergy = 0.0f;
						}
						else
						{
							// 右クリックしていない場合はシールドを解除する
							player.isShielding = false;
							// 次にシールドを使うときのために、展開時間をリセットする
							player.shieldFrames = 0;
							// シールドを使っていない間はエネルギーを回復する
							player.shieldEnergy += 0.4f;
							// 最大値を超えないように上限を設定する
							if (player.shieldEnergy > player.maxShieldEnergy) player.shieldEnergy = player.maxShieldEnergy;
						}
					}
				}

				// 防御中は移動速度を遅くする
				player.speed.x = player.isShielding ? 4.0f : 8.0f;
				// 毎フレーム速度を0に戻してから入力を反映する
				player.velocity.x = 0.0f;

				// ADキーで左右移動
				if (keys[DIK_A]) player.velocity.x -= player.speed.x;
				if (keys[DIK_D]) player.velocity.x += player.speed.x;

				// スペースを押した瞬間、地面にいるときだけジャンプ（二段ジャンプ）
				if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
				{
					// ジャンプ2回以下なら
					if (player.jumpCount < 2)
					{
						player.velocity.y = -17.0f;
						// ジャンプ回数を1増やす
						player.jumpCount++;
						// 接地状態を解除
						player.isGrounded = false;
					}
				}

				// 足場すり抜けタイマーが0より上なら
				if (player.dropThroughTimer > 0)
				{
					// 1フレーム減らす
					player.dropThroughTimer--;
				}

				// Sキーを押した瞬間、足場の上にいるならすり抜ける
				if (player.isGrounded && keys[DIK_S] && !preKeys[DIK_S])
				{
					// すり抜けタイマーを増やす
					player.dropThroughTimer = 12;
					// 接地状態を解除
					player.isGrounded = false;
				}

				// Rキーを押した瞬間、ストックを消去するか判定する
				if (keys[DIK_R] && !preKeys[DIK_R])
				{
					// ストックに黒弾が含まれているか
					bool hasBlack = false;
					// 現在ストックされている弾を順番に確認する
					for (int i = 0; i < player.stockCount; i++)
					{
						// 黒弾が見つかったらフラグをtrueにする
						if (player.stock[i] == BULLET_BLACK) hasBlack = true;
					}
					// 黒弾が含まれていない場いいだけ通常ストックを消去する
					if (!hasBlack)
					{
						// ストック数を0にする
						player.stockCount = 0;
						// ストック配列の各要素を初期化する
						for (int i = 0; i < 3; i++)
						{
							// 色を未設定にする
							player.stock[i] = BULLET_NONE;
							// ジャストガード情報もfalseに戻す
							player.stockJust[i] = false;
						}
					}
				}

				// 重力を加算
				player.velocity.y += player.acceleration.y;
				// X方向の速度を位置に反映
				player.position.x += player.velocity.x;

				// X軸方向の移動と当たり判定
				{
					// X軸移動時プレイヤーの四隅を計算
					int leftTile = static_cast<int>(player.position.x) / kChipSize;
					int rightTile = static_cast<int>(player.position.x + player.size.x - 1.0f) / kChipSize;
					int topTile = static_cast<int>(player.position.y) / kChipSize;
					int bottomTile = static_cast<int>(player.position.y + player.size.y - 1.0f) / kChipSize;

					// 右移動時の判定
					if (player.velocity.x > 0.0f)
					{
						if (map[topTile][rightTile] == BLOCK || map[bottomTile][rightTile] == BLOCK)
						{
							// ブロックの左端に押し戻す
							player.position.x = static_cast<float>(rightTile * kChipSize - player.size.x);
							player.velocity.x = 0.0f;
						}
					}
					// 左移動時の判定
					else if (player.velocity.x < 0.0f)
					{
						if (map[topTile][leftTile] == BLOCK || map[bottomTile][leftTile] == BLOCK)
						{
							// ブロックの右端に押し戻す
							player.position.x = static_cast<float>((leftTile + 1) * kChipSize);
							player.velocity.x = 0.0f;
						}
					}
				}

				// Y軸方向の移動と当たり判定
				float prevBottom = player.position.y + player.size.y;	// 移動前の足元Y座標
				player.position.y += player.velocity.y;

				{
					// Y軸移動後のプレイヤーの四隅を更新
					int leftTile = static_cast<int>(player.position.x) / kChipSize;
					int rightTile = static_cast<int>(player.position.x + player.size.x - 1.0f) / kChipSize;
					int topTile = static_cast<int>(player.position.y) / kChipSize;
					int bottomTile = static_cast<int>(player.position.y + player.size.y - 1.0f) / kChipSize;

					// 下移動時判定
					if (player.velocity.y > 0.0f)
					{
						if (map[bottomTile][leftTile] == BLOCK || map[bottomTile][rightTile] == BLOCK)
						{
							// ブロックの上端に押し戻す
							player.position.y = static_cast<float>(bottomTile * kChipSize - player.size.y);
							player.velocity.y = 0.0f;
							player.isGrounded = true;
							player.jumpCount = 0;
						}
						else if (player.dropThroughTimer == 0 && (map[bottomTile][leftTile] == FLOOR || map[bottomTile][rightTile] == FLOOR))
						{
							float floorTop = static_cast<float>(bottomTile * kChipSize);	// 足場の上端Ｙ座標

							// 前フレームの足元が足場の上端以下（＋少しの許容誤差）なら着地させる
							if (prevBottom <= floorTop + player.velocity.y)
							{
								player.position.y = floorTop - player.size.y;
								player.velocity.y = 0.0f;
								player.isGrounded = true;
								player.jumpCount = 0;
							}


						}
					}
					else if (player.velocity.y < 0.0f)
					{
						if (map[topTile][leftTile] == BLOCK || map[topTile][rightTile] == BLOCK)
						{
							// ブロックの下端に押し戻す
							player.position.y = static_cast<float>((topTile + 1) * kChipSize);
							player.velocity.y = 0.0f;
						}
					}
				}

				break;
			}

			case CLEAR:
			case GAMEOVER:
			{
				if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
				{
					currentScene = TITLE;
				}
				break;
			}
		}

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		switch (currentScene)
		{
			// タイトル画面の描画
			case TITLE:
			{
				Novice::DrawSprite(
					0, 0,
					kTitleTextureHandle,
					1.0f, 1.0f,
					0.0f,
					WHITE
				);
				break;
			}
			// チュートリアル画面の描画
			case TUTORIAL:
			{
				Novice::DrawSprite(
					0, 0,
					kTitleTextureHandle,
					1.0f, 1.0f,
					0.0f,
					0x000000AA
				);
				break;
			}

			// 戦闘画面の描画
			case BATTLE:
			{
				// 背景の描画
				Novice::DrawSprite(
					0, 0,
					kBackGroundTextureHandle,
					1.0f, 1.0f,
					0.0f,
					WHITE
				);
				// マップチップの描画
				for (int y = 0; y < kMapRows; y++)
				{
					for (int x = 0; x < kMapCols; x++)
					{
						if (map[y][x] == BLOCK)
						{
							Novice::DrawSprite(
								x* kChipSize,
								y* kChipSize,
								kMapChipTextureHandle,
								1.0f, 1.0f,
								0.0f,
								WHITE
							);
						}
						if (map[y][x] == FLOOR)
						{
							Novice::DrawSprite(
								x* kChipSize,
								y* kChipSize,
								kFloorTextureHandle,
								1.0f, 1.0f,
								0.0f,
								WHITE
							);
						}
					}
				}

				// プレイヤーの描画
				Novice::DrawSprite(
					static_cast<int>(player.position.x),
					static_cast<int>(player.position.y),
					kPlayerTextureHandle,
					1.0f, 1.0f,
					0.0f,
					WHITE
				);

				/// 扇シールドの描画
				// 展開しているときだけ扇の線を描画
				if (player.isShielding)
				{
					// プレイヤーの中心XY座標
					float playerXCenter = player.position.x + player.size.x / 2.0f;
					float playerYCenter = player.position.y + player.size.y / 2.0f;
					// マウス方向をシールドの中心角として求める
					float shieldAngle = atan2f(static_cast<float>(mouseY) - playerYCenter, static_cast<float>(mouseX) - playerXCenter);
					// シールドの内側、外側の半径
					float shieldRadiusMin = 30.0f;
					float shieldRadiusMax = 90.0f;
					// シールドの角度幅（約90度）
					float shieldAngleWidth = 1.57f;
					// 最初の8フレームはジャストガード用の色、それ以降は通常色
					unsigned int secterColor = (player.shieldFrames <= 8) ? 0xFFFF00AA : 0x00FFCC66;

					// 扇形を複数の線に分けて描画するための分割数
					int segments = 8;
					//扇形の開始角度
					float startAngle = shieldAngle - shieldAngleWidth / 2.0f;
					// 1本ごとの角度の間隔
					float angleStep = shieldAngleWidth / segments;
					// 開始角度から終了角度まで線を順番に描く
					for (int s = 0; s <= segments; s++)
					{
						// 現在描画する線の角度
						float currentAngle = startAngle + angleStep * s;
						// 内側の円周上のXY座標
						float x1 = playerXCenter + cosf(currentAngle) * shieldRadiusMin;
						float y1 = playerYCenter + sinf(currentAngle) * shieldRadiusMin;
						// 外側の円周上のXY座標
						float x2 = playerXCenter + cosf(currentAngle) * shieldRadiusMax;
						float y2 = playerYCenter + sinf(currentAngle) * shieldRadiusMax;
						// 内側と外側を結ぶ線を描画
						Novice::DrawLine(
							static_cast<int>(x1),
							static_cast<int>(y1),
							static_cast<int>(x2),
							static_cast<int>(y2),
							secterColor
						);
					}
				}

				///==================================================
				/// UI
				///==================================================
				// プレイヤーHPゲージ背景
				Novice::DrawBox(
					80, 990,
					300, 20,
					0.0f,
					0x333333FF,
					kFillModeSolid
				);
				//プレイヤー残りHP
				Novice::DrawBox(
					80, 990,
					static_cast<int>(300.0f * (static_cast<float>(player.hp) / static_cast<float>(player.maxHp))),
					20,
					0.0f,
					0x33FF66FF,
					kFillModeSolid
				);
				// プレイヤーHPを数値表示
				Novice::ScreenPrintf(80, 970, "PLAYER HP : %d", player.hp);

				// シールドエネルギーゲージ背景
				Novice::DrawBox(
					80, 1030,
					300, 16,
					0.0f,
					0x333333FF,
					kFillModeSolid
				);
				// 残りエネルギー
				Novice::DrawBox(
					80, 1030,
					static_cast<int>(300.0f * (player.shieldEnergy / player.maxShieldEnergy)),
					16,
					0.0f,
					0x00CCFFFF,
					kFillModeSolid
				);
				// シールドエネルギー説明
				Novice::ScreenPrintf(80, 1012, "SHIELD ENERGY");

				break;
			}

			case CLEAR:
			{
				Novice::DrawSprite(
					0, 0,
					kClearTextureHandle,
					1.0f, 1.0f,
					0.0f,
					WHITE
				);

				break;
			}

			case GAMEOVER:
			{
				Novice::DrawSprite(
					0, 0,
					kGameOverTextureHandle,
					1.0f, 1.0f,
					0.0f,
					WHITE
				);

				break;
			}
		}

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
