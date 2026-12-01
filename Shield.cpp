#include "Shield.h"
#include <Novice.h>
#include <math.h>
#include "Game.h"

const int kShieldSize = 96;
const int kShieldFrameCount = 14;
const float kPi = 3.14159265f;

// 盾の更新と弾の吸収
void AbsorbBullet(Player& player, Bullet bullets[])
{
    player.isShielding = false;

    if (Novice::IsPressMouse(1)) {
        player.isShielding = true;
    }
    else
    {
        player.isShielding = false;
    }

    for (int i = 0; i < kMaxBullet; i++) {
        if (!bullets[i].isAlive) {
            continue;
        }

        float dx = bullets[i].position.x - player.position.x;
        float dy = bullets[i].position.y - player.position.y;

        float distance = sqrtf(dx * dx + dy * dy);

        // 盾の範囲内
        if (player.isShielding && distance < 65.0f) {

            // 3個未満なら吸収
            if (player.stockCount < 3) {

                // 吸収した弾の色を保存
                player.stock[player.stockCount] = bullets[i].colorType;

                // ジャスト吸収したかを保存
                player.stockJust[player.stockCount] = bullets[i].isJust;

                // ストック数を増やす
                player.stockCount++;

                // 吸収した弾を消す
                bullets[i].isAlive = false;
            }
        }
    }
}

void UpdateShield(Player& player)
{
    player.isShielding = Novice::IsPressMouse(1);

    float playerCenterX =
        player.position.x + player.size.x / 2.0f;

    float playerCenterY =
        player.position.y + player.size.y / 2.0f;

    int mouseX = 0;
    int mouseY = 0;

    Novice::GetMousePosition(&mouseX, &mouseY);

    float dx = mouseX - playerCenterX;
    float dy = mouseY - playerCenterY;

    float angle = atan2f(dy, dx);

    if (angle < 0.0f) {
        angle += 2.0f * kPi;
    }

    player.shieldFrame =
        static_cast<int>(
            angle / (2.0f * kPi) * kShieldFrameCount + 0.5f
            );

    player.shieldFrame %= kShieldFrameCount;

    player.shieldFrame =
        (kShieldFrameCount - player.shieldFrame)
        % kShieldFrameCount;
}

// 盾の描画
void DrawShield(Player& player, int shieldTextureHandle)
{
    if (!player.isShielding) {
        return;
    }

    // プレイヤーの中心座標
    float playerX =
        player.position.x + player.size.x / 2.0f;

    float playerY =
        player.position.y + player.size.y / 2.0f;

    Novice::DrawSpriteRect(
        static_cast<int>(playerX) - kShieldSize / 2,
        static_cast<int>(playerY) - kShieldSize / 2,
        player.shieldFrame * kShieldSize,
        0,
        kShieldSize,
        kShieldSize,
        shieldTextureHandle,
        1.0f,
        1.0f,
        0.0f,
        0xFFFFFFFF
    );
}