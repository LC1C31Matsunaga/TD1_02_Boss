#include "Player.h"
#include "Stage.h"
#include <Novice.h>
#define _USE_MATH_DEFINES
#include <math.h>

constexpr int32_t kPlayerFrameCount = 4;
constexpr int32_t kPlayerFrameSize = 72;
constexpr int32_t kAnimationInterval = 8;
constexpr int32_t kShieldFrameCount = 14;
constexpr int32_t kMaxStock = 3;

Player::Player()
{
	Reset();
}

void Player::Reset()
{
	position_ = { static_cast<float>(kChipSize) * 3,static_cast<float>(kChipSize) * 13 };
	speed_ = { 8.0f,8.0f };
	velocity_ = { 0.0f,0.0f };
	acceleration_ = { 0.0f,0.8f };
	size_ = { 72.0f,72.0f };
	hp_ = 100;
	maxHp_ = 100;
	isMoving_ = false;
	isFacingRight_ = true;
	frame_ = 0;
	animationTimer_ = 0;
	isGrounded_ = false;
	jumpCount_ = 0;
	dropThroughTimer_ = 0;
	isShielding_ = false;
	shieldSize_ = 96.0f;
	shieldFrames_ = 0;
	shieldEnergy_ = 100.0f;
	maxShieldEnergy_ = 100.0f;
	shieldCollTime_ = 0;
	stunTimer_ = 0;
	stock_[0] = BULLET_NONE;
	stock_[1] = BULLET_NONE;
	stock_[2] = BULLET_NONE;
	stockJust_[0] = false;
	stockJust_[1] = false;
	stockJust_[2] = false;
	stockCount_ = 0;
}

// シールドの処理
void Player::UpdateShield(bool isRightClick)
{
	if (stunTimer_ > 0)
	{
		stunTimer_--;
		isShielding_ = false;
		return;
	}

	if (isRightClick && shieldEnergy_ > 0.0f && shieldCollTime_ == 0)
	{
		if (!isShielding_)
		{
			isShielding_ = true;
			shieldFrames_ = 0;
			shieldCollTime_ = 0;
		}
		shieldFrames_++;
		shieldEnergy_ -= 0.7f;
		if (shieldEnergy_ < 0.0f)
		{
			shieldEnergy_ = 0.0f;
			isShielding_ = false;
			shieldCollTime_ = 60;
		}
	}
	else if (shieldCollTime_ > 0.0f)
	{
		shieldCollTime_--;
		isShielding_ = false;
		shieldEnergy_ = 0.0f;
	}
	else
	{
		isShielding_ = false;
		shieldFrames_ = 0;
		shieldEnergy_ += 0.35f;
		if (shieldEnergy_ > maxShieldEnergy_)
		{
			shieldEnergy_ = maxShieldEnergy_;
		}
	}
}

void Player::UpdateMovement(const char* keys, const char* preKeys, const Stage& stage)
{
	speed_.x = isShielding_ ? 4.0f : 8.0f;
	velocity_.x = 0.0f;

	if (keys[DIK_A])
	{
		velocity_.x -= speed_.x;
	}
	if (keys[DIK_D])
	{
		velocity_.x += speed_.x;
	}

	if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
	{
		if (jumpCount_ < 2)
		{
			velocity_.y = -17.0f;
			jumpCount_++;
			isGrounded_ = false;
		}
	}

	if (dropThroughTimer_ > 0)
	{
		dropThroughTimer_--;
	}

	if (isGrounded_ && keys[DIK_S] && !preKeys[DIK_S])
	{
		dropThroughTimer_ = 12;
		isGrounded_ = false;
	}

	velocity_.y += acceleration_.y;
	position_.x += velocity_.x;

	// X軸方向の移動と当たり判定
	{
		int32_t leftTile = static_cast<int>(position_.x) / kChipSize;
		int32_t rightTile = static_cast<int>(position_.x + size_.x - 1.0f) / kChipSize;
		int32_t topTile = static_cast<int>(position_.y) / kChipSize;
		int32_t bottomTile = static_cast<int>(position_.y + size_.y - 1.0f) / kChipSize;

		if (velocity_.x > 0.0f)
		{
			if (stage.GetChip(topTile,rightTile) == BLOCK || stage.GetChip(bottomTile,rightTile) == BLOCK)
			{
				position_.x = static_cast<float>(rightTile * kChipSize - size_.x);
				velocity_.x = 0.0f;
			}
			isFacingRight_ = true;
		}
		else if (velocity_.x < 0.0f)
		{
			if (stage.GetChip(topTile, leftTile) == BLOCK || stage.GetChip(bottomTile, leftTile) == BLOCK)
			{
				position_.x = static_cast<float>((leftTile + 1) * kChipSize);
				velocity_.x = 0.0f;
			}
			isFacingRight_ = false;
		}
	}

	isMoving_ = (velocity_.x != 0.0f);

	// Y軸方向の移動と当たり判定
	float prevBottom = position_.y + size_.y;	// 移動前の足元Y座標
	position_.y += velocity_.y;

	{
		// Y軸移動後のプレイヤーの四隅を更新
		int32_t leftTile = static_cast<int>(position_.x) / kChipSize;
		int32_t rightTile = static_cast<int>(position_.x + size_.x - 1.0f) / kChipSize;
		int32_t topTile = static_cast<int>(position_.y) / kChipSize;
		int32_t bottomTile = static_cast<int>(position_.y + size_.y - 1.0f) / kChipSize;

		// 下移動
		if (velocity_.y > 0.0f)
		{
			if (stage.GetChip(bottomTile, leftTile) == BLOCK || stage.GetChip(bottomTile, rightTile) == BLOCK)
			{
				// ブロックの上端に押し戻す
				position_.y = static_cast<float>(bottomTile * kChipSize - size_.y);
				velocity_.y = 0.0f;
				isGrounded_ = true;
				jumpCount_ = 0;
			}
			else if (dropThroughTimer_ == 0 && (stage.GetChip(bottomTile, leftTile) == FLOOR || stage.GetChip(bottomTile, rightTile) == FLOOR))
			{
				float floorTop = static_cast<float>(bottomTile * kChipSize);

				if (prevBottom <= floorTop + velocity_.y)
				{
					position_.y = floorTop - size_.y;
					velocity_.y = 0.0f;
					isGrounded_ = true;
					jumpCount_ = 0;
				}
			}
		}
		else if (velocity_.y < 0.0f)
		{
			if (stage.GetChip(topTile, leftTile) == BLOCK || stage.GetChip(topTile, rightTile) == BLOCK)
			{
				position_.y = static_cast<float>((topTile + 1) * kChipSize);
				velocity_.y = 0.0f;
			}
		}
	}

	if (isMoving_)
	{
		animationTimer_++;

		if (animationTimer_ >= kAnimationInterval)
		{
			animationTimer_ = 0;

			frame_++;

			if (frame_ >= kPlayerFrameCount)
			{
				frame_ = 0;
			}
		}
	}
	else
	{
		frame_ = 0;
		animationTimer_ = 0;
	}
}

void Player::UpdateStockClear(const char* keys, const char* preKeys)
{
	if (keys[DIK_R] && !preKeys[DIK_R])
	{
		bool hasBlack = false;

		for (int i = 0; i < stockCount_; i++)
		{
			if (stock_[i] == BULLET_BLACK)
			{
				hasBlack = true;
			}
		}

		if (!hasBlack)
		{
			stockCount_ = 0;

			for (int i = 0; i < 3; i++)
			{
				stock_[i] = BULLET_NONE;

				stockJust_[i] = false;
			}
		}
	}
}

void Player::Update(const char* keys, const char* preKeys, bool isRightClick, const Stage& stage)
{
	UpdateShield(isRightClick);
	UpdateMovement(keys, preKeys, stage);
	UpdateStockClear(keys, preKeys);
}

void Player::Draw(int playerTextureHandle, int playerMoveTextureHandle, int shieldTextureHandle, int mouseX, int mouseY) const
{
	int drawX = static_cast<int>(position_.x);
	int drawY = static_cast<int>(position_.y);
	int currentTexture = playerTextureHandle;
	int srcX = 0;
	float playerScaleX = 1.0f;

	if (isMoving_)
	{
		currentTexture = playerMoveTextureHandle;
		srcX = frame_ * kPlayerFrameSize;
		playerScaleX = 1.0f / static_cast<float>(kPlayerFrameCount);
	}

	if (!isFacingRight_)
	{
		playerScaleX = -playerScaleX;
		drawX += static_cast<int>(size_.x);
	}

	Novice::DrawSpriteRect(
		drawX,
		drawY,
		srcX,
		0,
		kPlayerFrameSize,
		kPlayerFrameSize,
		currentTexture,
		playerScaleX,
		1.0f,
		0.0f,
		0xFFFFFFFF
	);

	if (isShielding_)
	{
		// プレイヤーの中心XY座標
		float playerXCenter = position_.x + size_.x / 2.0f;
		float playerYCenter = position_.y + size_.y / 2.0f;
		// マウス方向をシールドの中心角として求める
		float shieldAngle = atan2f(static_cast<float>(mouseY) - playerYCenter, static_cast<float>(mouseX) - playerXCenter);
		// シールドの内側、外側の半径
		float shieldRadiusMin = 30.0f;
		float shieldRadiusMax = 90.0f;
		// シールドの角度幅（約90度）
		float shieldAngleWidth = 1.57f;
		// 最初の8フレームはジャストガード用の色、それ以降は通常色
		unsigned int secterColor = (shieldFrames_ <= 8) ? 0xFFFF00AA : 0x00FFCC66;

		// 扇形を複数の線に分けて描画するための分割数
		int segments = 8;
		//扇形の開始角度
		float startAngle = shieldAngle - shieldAngleWidth / 2.0f;
		// 1本ごとの角度の間隔
		float angleStep = shieldAngleWidth / segments;
		// 開始角度から終了角度まで線を順番に描く
		for (int32_t s = 0; s <= segments; s++)
		{
			// 現在描画する線の角度
			float currentAngle = startAngle + angleStep * s;
			// 内側の円周上のXY座標
			float x1 = playerXCenter + cosf(currentAngle) * shieldRadiusMin;
			float y1 = playerYCenter + sinf(currentAngle) * shieldRadiusMin;
			// 外側の円周上のXY座標
			float x2 = playerXCenter + cosf(currentAngle) * shieldRadiusMax;
			float y2 = playerYCenter + sinf(currentAngle) * shieldRadiusMax;
			// 内側と外側を結ぶ線を描画
			Novice::DrawLine(
				static_cast<int>(x1),
				static_cast<int>(y1),
				static_cast<int>(x2),
				static_cast<int>(y2),
				secterColor
			);
		}

		float dx = (float) mouseX - position_.x;
		float dy = (float) mouseY - position_.y;
		float angle = atan2f(dy, dx);

		if (angle < 0.0f)
		{
			angle += 2.0f * (float) M_PI;
		}

		int32_t shieldTextureFrame = static_cast<int>(angle / (2.0f * M_PI) * kShieldFrameCount + 0.5f);
		shieldTextureFrame %= kShieldFrameCount;

		shieldTextureFrame = (kShieldFrameCount - shieldTextureFrame) % kShieldFrameCount;

		// シールド描画
		Novice::DrawSpriteRect(
			static_cast<int>(position_.x - 12.0f),
			static_cast<int>(position_.y - 12.0f),
			static_cast<int>(shieldTextureFrame) * static_cast<int>(shieldSize_),
			0,
			static_cast<int>(shieldSize_),
			static_cast<int>(shieldSize_),
			shieldTextureHandle,
			1.0f / kShieldFrameCount,
			1.0f,
			0.0f,
			WHITE
		);
	}
}

void Player::DrawUI() const
{
	Novice::DrawBox(
		80, 990,
		300, 20,
		0.0f,
		0x333333FF,
		kFillModeSolid
	);
	Novice::DrawBox(
		80, 990,
		static_cast<int>(300.0f * (static_cast<float>(hp_) / static_cast<float>(maxHp_))),
		20,
		0.0f,
		0x33FF66FF,
		kFillModeSolid
	);
	Novice::ScreenPrintf(80, 970, "PLAYER HP : %d", hp_);

	Novice::DrawBox(
		80, 1030,
		300, 16,
		0.0f,
		0x333333FF,
		kFillModeSolid
	);
	Novice::DrawBox(
		80, 1030,
		static_cast<int>(300.0f * (shieldEnergy_ / maxShieldEnergy_)),
		16,
		0.0f,
		0x00CCFFFF,
		kFillModeSolid
	);
	Novice::ScreenPrintf(80, 1012, "SHIELD ENERGY");
}
