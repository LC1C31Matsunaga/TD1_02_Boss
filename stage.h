#pragma once
#include "Game.h"

class Stage
{
public:
	Stage();
	// マップを初期配置に戻す
	void Reset();
	// マップチップを描画
	void Draw(int blockTextureHandle, int floorTextureHandle) const;

	// プレイヤーの地形判定で使う、マップ値
	int GetChip(int row, int col) const;

private:
	int map_[kMapRows][kMapCols];
};
