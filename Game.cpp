#include <Novice.h>
#include "Game.h"

void Game::Isit()
{
	playerTextureHandle_ = Novice::LoadTexture("./Resources/player.png");
	shieldTextureHandle_ = Novice::LoadTexture("./Resources/shield.png");
	//bulletTextureHandle = Novice::LoadTexture("./Resources/bullet.png");
	blockTextureHandle_ = Novice::LoadTexture("./Resources/block.png");
	floorTextureHandle_ = Novice::LoadTexture("./Resources/floor.png");
	titleTextureHandle_ = Novice::LoadTexture("./Resources/title.png");
	backGroundTextureHandle_ = Novice::LoadTexture("./Resources/backGround.png");
	clearTextureHandle_ = Novice::LoadTexture("./Resources/clear.png");
	gameOverTextureHandle_ = Novice::LoadTexture("./Resources/gameOver.png");
}

//// 初期状態へ戻す関数
//auto ResetGame = [&] ()
//	{
//		// プレイヤー初期化
//		player =
//		{
//			.position = { static_cast<float>(kChipSize) * 3,static_cast<float>(kChipSize) * 13 },
//			.speed = { 8.0f,8.0f },
//			.velocity = { 0.0f,0.0f },
//			.acceleration = { 0.0f,0.8f },
//			.size{ 72.0f,72.0f },
//			.hp = 100,
//			.maxHp = 100,
//			.isGrounded = false,
//			.jumpCount = 0,
//			.dropThroughTimer = 0,
//			.isShielding = false,
//			.shieldSize = 96.0f,
//			.shieldFrames = 0,
//			.shieldEnergy = 100.0f,
//			.maxShieldEnergy = 100.0f,
//			.shieldCoolTime = 0,
//			.stunTimer = 0,
//			.stock = { BULLET_NONE,BULLET_NONE,BULLET_NONE },
//			.stockJust = { false,false,false },
//			.stockCount = 0
//		};
//		// ボス初期化
//		boss =
//		{
//			.position = { 1400.0f,1400.0f },
//			.velocity = { 0.0f,0.0f },
//			.size = { 128.0f,128.0f },
//			.hp = 1000.0f, .maxHp = 1000.0f,
//			.currentForm = BOSS_RED,
//			.nextForm = BOSS_RED,
//			.formTimer = 600,
//			.shiftTimer = 0,
//			.attackTimer = 60,
//			.freezeTimer = 0,
//			.poisonTimer = 0,
//			.poisonDamage = 0,
//			.hasIceShield = false,
//			.iceShieldHp = 0,
//			.phase = 1
//		};
//
//		// すべての敵弾を非アクティブにして画面から消す
//		for (int32_t i = 0; i < kMaxBullets; i++)
//		{
//			enemiesBullets[i].isAlive = false;
//		}
//		// プレイヤー弾とエフェクトを初期化
//		for (int32_t i = 0; i < 50; i++)
//		{
//			playerBullets[i].isAlive = false;
//			effect[i].isAlive = false;
//		}
//		// 小型敵を非アクティブにする
//		for (int32_t i = 0; i < 3; i++)
//		{
//			turrets[i].isAlive = false;
//		}
//		// ヒットストップを解除
//		hitStopTimer = 0;
//	};