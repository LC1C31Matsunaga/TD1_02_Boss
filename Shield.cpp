#include "Shield.h"
#include "Game.h"
#include "Player.h"
#include <Novice.h>
#define _USE_MATH_DEFINES
#include <math.h>

void Shield::Reset()
{
	isShielding_ = false;
	frames_ = 0;
	energy_ = 100.0f;
	maxEnergy_ = 100.0f;
	coolTime_ = 0;
}

void Shield::Update(bool isRightClick, bool isStunned)
{
	// 気絶中はシールドを強制解除する
	if (isStunned)
	{
		isShielding_ = false;
		return;
	}

	// 右クリック中で、エネルギーとクールタイムに余裕があれば展開する
	if (isRightClick && energy_ > 0.0f && coolTime_ == 0)
	{
		if (!isShielding_)
		{
			isShielding_ = true;
			frames_ = 0;
			coolTime_ = 0;
		}
		frames_++;
		energy_ -= 0.75f;

		// エネルギーを使い切ったら解除してクールタイムを設定する
		if (energy_ < 0.0f)
		{
			energy_ = 0.0f;
			isShielding_ = false;
			coolTime_ = 60;
		}
	}
	else if (coolTime_ > 0)
	{
		// クールタイム中は解除したままエネルギーを0に保つ
		coolTime_--;
		isShielding_ = false;
		energy_ = 0.0f;
	}
	else
	{
		// 非展開中は閉じてエネルギーを少しずつ回復する
		isShielding_ = false;
		frames_ = 0;
		energy_ += 0.4f;
		if (energy_ > maxEnergy_)
		{
			energy_ = maxEnergy_;
		}
	}
}

void Shield::Draw(float playerCenterX, float playerCenterY, int mouseX, int mouseY)
{
	// 展開していないときは描画しない
	if (!isShielding_)
	{
		return;
	}

	// プレイヤー中心からマウス方向への角度を求める
	float shieldAngle = atan2f(
		static_cast<float>(mouseY) - playerCenterY,
		static_cast<float>(mouseX) - playerCenterX);

	const float shieldRadiusMin = 30.0f;
	const float shieldRadiusMax = 90.0f;
	const float shieldAngleWidth = static_cast<float>(M_PI_2);

	// 展開開始から8フレーム以内はジャストガード用の色にする
	const unsigned int sectorColor = (frames_ <= 8) ? 0xFFFF00AA : 0x00FFCC66;

	const int segments = 8;

	float startAngle = shieldAngle - shieldAngleWidth / 2.0f;
	float angleStep = shieldAngleWidth / segments;

	for (int s = 0; s <= segments; s++)
	{
		float currentAngle = startAngle + angleStep + s;
		float x1 = playerCenterX + cosf(currentAngle) * shieldRadiusMin;
		float y1 = playerCenterY + sinf(currentAngle) * shieldRadiusMin;
		float x2 = playerCenterX + cosf(currentAngle) * shieldRadiusMax;
		float y2 = playerCenterY + sinf(currentAngle) * shieldRadiusMax;

		Novice::DrawLine(
			static_cast<int>(x1),
			static_cast<int>(y1),
			static_cast<int>(x2),
			static_cast<int>(y2),
			sectorColor);
	}
}