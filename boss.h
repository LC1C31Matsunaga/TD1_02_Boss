#pragma once
#include "Game.h"
#include "Player.h"
#include "Bullet.h"



class Boss
{
public:
	Boss();
	Vector2 position;
	Vector2 velocity;
	Vector2 size;
	float hp, maxHp;
	BossForm currentForm;		// 現在のフォーム
	BossForm nextForm;			// 次のフォーム

	int formTimer;
	int shiftTimer;				//フォームチェンジ
	int attackTimer;
	int freezeTimer;
	int poisonDamage;

	bool hasIceShield;
	int iceShieldHp;
	int phase;

private:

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

void BossShoot(Boss& boss, Player& player, Bullet bullets[]);

