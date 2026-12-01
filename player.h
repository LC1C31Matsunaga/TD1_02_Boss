#pragma once
#include "Game.h"

class Stage;

class Player
{
public:
	Player();

	void Reset();
	void Update(const char* keys, const char* preKeys, bool isRightClick, const Stage& stage);
	void Draw(int playerTextureHandle, int playerMoveTextureHandle, int shieldTextureHandle, int mouseX, int mouseY) const;
	void DrawUI() const;

private:
	void UpdateShield(bool isRightClick);
	void UpdateMovement(const char* keys, const char* preKeys, const Stage& stage);
	void UpdateStockClear(const char* keys, const char* preKeys);

	Vector2 position_;
	Vector2 speed_;
	Vector2 velocity_;
	Vector2 acceleration_;
	Vector2 size_;
	int hp_;
	int maxHp_;

	bool isMoving_;
	bool isFacingRight_;	// 右向いてるか
	int frame_;
	int animationTimer_;

	bool isGrounded_;
	int jumpCount_;
	int dropThroughTimer_;

	bool isShielding_;
	float shieldSize_;
	int shieldFrames_;
	float shieldEnergy_;
	float maxShieldEnergy_;
	int shieldCollTime_;
	int stunTimer_;

	BulletColor stock_[3];
	bool stockJust_[3];
	int stockCount_;
};
