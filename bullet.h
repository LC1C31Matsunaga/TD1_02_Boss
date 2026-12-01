#pragma once
#include "Game.h"


class Bullet {
public:
	Bullet();

	bool isAlive;
	Vector2 position;
	Vector2 velocity;
	float radius;
	BulletColor colorType;
	RecipeType recipe;
	float damage;
	bool isJust;			// ジャスト吸収したか
	bool isHitting;			// 当たったか
	int respawnTimer;
	int hitCooldown;
	unsigned int color = 1;
	

};

void UpdateBullets(Bullet bullets[]);