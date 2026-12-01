#pragma once
#include "Game.h"
#include "Bullet.h"
// プレイヤー

class Player {
public:

	Player();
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
	int shieldFrame; // 盾のアニメーション番号
	bool isShielding;			// 盾を構えているか
	int shieldFrames;
	float shieldEnergy;			// 展開エネルギー
	float maxShieldEnergy;		// 最大展開エネルギー
	int stunTimer;				// 行動不能タイマー

	BulletColor stock[3];		// 吸収した弾
	bool stockJust[3];			// ジャスト吸収した弾
	int stockCount;				// ストック内の弾の数
};

void UpdateShield(Player& player);
void AbsorbBullet(Player& player, Bullet bullets[]);
void DrawShield(Player& player, int shieldTextureHandle);