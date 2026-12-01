#include "Bullet.h"




 
void UpdateBullets(Bullet bullets[]) 
{

	for (int i = 0; i < kMaxBullet; i++) {
		if (bullets[i].isAlive) {
			bullets[i].position.x += bullets[i].velocity.x;
			bullets[i].position.y += bullets[i].velocity.y;

			// 画面外に出たら消す
			if (bullets[i].position.x < 0 || bullets[i].position.x > 1280 || bullets[i].position.y < 0 || bullets[i].position.y > 720) {
				bullets[i].isAlive = false;
			}
		}
	}
}

Bullet::Bullet()
{
	isAlive = false;
	position = { 0.0f, 0.0f };
	velocity = { 0.0f, 0.0f };
}
