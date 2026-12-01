#include <Novice.h>
#include <string.h>
#include <stdint.h>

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


// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, kWindowWidth, kWindowHeight);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	Scene currentScene = TITLE;
	int32_t hitStopTimer = 0;

	Stage stage;
	Player player;

	int playerTextureHandle = Novice::LoadTexture("./Resources/player.png");
	int playerMoveTextureHandle = Novice::LoadTexture("./Resources/test.png");
	int shieldTextureHandle = Novice::LoadTexture("./Resources/shield.png");
	//int bulletTextureHandle = Novice::LoadTexture("./Resources/bullet.png");
	int blockTextureHandle = Novice::LoadTexture("./Resources/block.png");
	int floorTextureHandle = Novice::LoadTexture("./Resources/floor.png");
	int titleTextureHandle = Novice::LoadTexture("./Resources/title.png");
	int backGroundTextureHandle = Novice::LoadTexture("./Resources/backGround.png");
	int clearTextureHandle = Novice::LoadTexture("./Resources/clear.png");
	int gameOverTextureHandle = Novice::LoadTexture("./Resources/gameOver.png");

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

		int32_t mouseX, mouseY = 0;
		// マウスカーソルの位置を取得する
		Novice::GetMousePosition(&mouseX, &mouseY);
		// マウス右クリックが押され続けているか取得（シールド用）
		bool isRightClick = Novice::IsPressMouse(1);
		// マウス左クリックを押した瞬間かどうか取得（攻撃用）
		//bool isLeftTrigger = Novice::IsTriggerMouse(0);

		switch (currentScene)
		{
			/// タイトル画面の処理
			case TITLE:
				if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
				{
					stage.Reset();
					player.Reset();
					hitStopTimer = 0;
					currentScene = TUTORIAL;
				}
				break;

			/// チュートリアル画面の処理
			case TUTORIAL:
				if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
				{
					currentScene = BATTLE;
				}
				break;

			/// 戦闘画面の処理
			case BATTLE:
			{
				if (hitStopTimer > 0)
				{
					hitStopTimer--;
				}
				else
				{
					player.Update(keys, preKeys, isRightClick, stage);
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
			/// タイトル画面の描画
			case TITLE:
			{
				Novice::DrawSprite(
					0, 0,
					titleTextureHandle,
					1.0f, 1.0f,
					0.0f,
					WHITE
				);
				break;
			}
			/// チュートリアル画面の描画
			case TUTORIAL:
			{
				Novice::DrawSprite(
					0, 0,
					titleTextureHandle,
					1.0f, 1.0f,
					0.0f,
					0x000000AA
				);
				break;
			}

			/// 戦闘画面の描画
			case BATTLE:
			{
				// 背景の描画
				Novice::DrawSprite(
					0, 0,
					backGroundTextureHandle,
					1.0f, 1.0f,
					0.0f,
					WHITE
				);
				stage.Draw(blockTextureHandle, floorTextureHandle);
				player.Draw(playerTextureHandle, playerMoveTextureHandle, shieldTextureHandle, mouseX, mouseY);
				player.DrawUI();

				break;
			}

			/// クリア画面の描画
			case CLEAR:
			{
				Novice::DrawSprite(
					0, 0,
					clearTextureHandle,
					1.0f, 1.0f,
					0.0f,
					WHITE
				);

				break;
			}
			/// ゲームオーバー画面の描画
			case GAMEOVER:
			{
				Novice::DrawSprite(
					0, 0,
					gameOverTextureHandle,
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
