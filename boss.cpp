#include "Boss.h"
#include "Game.h"
#include "Bullet.h"
#include <stdlib.h>
#include <math.h>
#include "Player.h"

void BossShoot(Boss& boss, Player& player, Bullet bullets[])
{
    boss.attackTimer++;

    if (boss.attackTimer >= 60) {

        // 攻撃タイマーをリセット
        boss.attackTimer = 0;

        // 使用されていない弾を探す
        for (int i = 0; i < kMaxBullet; i++) {

            if (!bullets[i].isAlive) {

                // プレイヤーに向かう方向
                float dx = player.position.x - boss.position.x;
                float dy = player.position.y - boss.position.y;

                // 方向ベクトルの長さ
                float length = sqrtf(dx * dx + dy * dy);

                // 正規化
                if (length != 0.0f) {
                    dx /= length;
                    dy /= length;
                }

                // 弾の初期位置
                bullets[i].position = boss.position;

                // 弾の速度
                bullets[i].velocity.x = dx * 4.0f;
                bullets[i].velocity.y = dy * 4.0f;

                // 弾の色をランダムに決定
                bullets[i].colorType =
                    static_cast<BulletColor>(rand() % 4);

                // 弾の状態を初期化
                bullets[i].isJust = false;
                bullets[i].isHitting = false;
                bullets[i].respawnTimer = 0;
                bullets[i].hitCooldown = 0;

                // 弾を有効化
                bullets[i].isAlive = true;

                // 1発発射したら終了
                break;
            }
        }
    }
}

Boss::Boss()
{
    attackTimer = 0;
}
