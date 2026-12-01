#pragma once

#include "Player.h"
#include "Bullet.h"

// 盾の更新
void UpdateShield(Player& player);

// 弾の吸収
void AbsorbBullet(Player& player, Bullet bullets[]);

// 盾の描画
void DrawShield(Player& player, int shieldTextureHandle);
