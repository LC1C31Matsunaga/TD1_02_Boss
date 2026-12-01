#include "Player.h"
#include <Novice.h>
#include <math.h>
#include "Game.h"
#include "Bullet.h"

const int kShieldSize = 96;
const int kShieldFrameCount = 14;
const float kPi = 3.14159265f;


Player::Player()
{
    isShielding = false;
    stockCount = 0;
    shieldFrame = 0;
}
