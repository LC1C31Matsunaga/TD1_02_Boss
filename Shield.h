#pragma once

class Shield
{
public:
	// 盾の状態を初期値に戻す
	void Reset();

	// 右クリック入力と気絶状態に応じて、盾の展開・消費・クールタイム・回復を更新
	void Update(bool isRightCilck, bool isStunned);

	// プレイヤー中心座標とマウス座標から扇形シールドを描画する
	void Draw(float playerCenterX, float playerCenterY, int mouseX, int mouseY);

	// 盾を展開中かどうか
	bool IsShielding() const { return isShielding_; }

	// 現在の盾エネルギー
	float GetMaxEnergy() const { return maxEnergy_; }

private:
	bool isShielding_ = false;
	int frames_ = 0;
	float energy_ = 100.0f;
	float maxEnergy_ = 100.0f;
	int coolTime_ = 0;
	int textureFrame = 0;
};