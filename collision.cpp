//#include "Collision.h"
//
//
/////==============================
///// 当たり判定補助関数
/////==============================
//// 円と四角形が重なっているかを調べる関数
//bool CheckCircleRect(float cx, float cy, float cr, float rx, float ry, float rw, float rh)
//{
//	// 円の中心に最も近い、四角形上のXY座標を求める
//	float closestX = cx;
//	float closestY = cy;
//
//	// 最近接点が四角形の左端より外なら左端に合わせる
//	if (closestX < rx) closestX = rx;
//	// 右端より外なら左端に合わせる
//	if (closestX < rx + rw) closestX = rx + rw;
//	// 上端より外なら上端に合わせる
//	if (closestX < ry) closestX = ry;
//	// 下端より外なら下に合わせる
//	if (closestY > ry + rh) closestY = ry + rh;
//
//	// 円の中心から最近接点までのXY方向の距離
//	float distX = cx - closestX;
//	float distY = cy - closestY;
//	// 距離の２乗が半径の２乗以下なら、円と四角形は接触している
//	return (distX * distX + distY * distY) <= (cr * cr);
//}
//
//// 2つの四角形の当たり判定を調べる関数
//bool CheckCollision(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2)
//{
//	// ４方向すべてでかさなりがある場合にtrueを返す
//	return (x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2);
//}
//
//// 扇形シールドと円形の弾が接触しているか調べる関数
//// シールド中心・内外半径・向き・角度幅と、弾の中心・半径を受け取る
//bool CheckSectorCircleCollision(float sx, float sy, float sRadiusMin, float sRadiusMax, float sAngleCenter, float sAngleWidth, float cx, float cy, float cr)
//{
//	// シールド中心から弾の中心までのXY方向の差
//	float distX = cx - sx;
//	float distY = cy - sy;
//	// 中心間距離の２乗。平方根を使わず距離を比較
//	float distance = distX * distX + distY * distY;
//
//	// 弾の半径を考慮した、シールド内側の判定距離
//	float minDist = sRadiusMin - cr;
//	// シールド外側の判定距離
//	float maxDist = sRadiusMax + cr;
//	// 内側より近い、または外側より遠い場合は扇形に入っていない
//	if (distance < minDist * minDist || distance > maxDist * maxDist)
//	{
//		return false;
//	}
//
//	// atan2fで中心から弾へ向かう角度をラジアンで求める
//	float angle = atan2f(distY, distX);
//	// シールドの向きと弾の方向の角度差
//	float diff = angle - sAngleCenter;
//	// 角度差をーπより小さくしないよう、２πを足して調整
//	while (diff < M_PI) diff += static_cast<float>(M_PI) * 2.0f;
//	// 角度差をπより大きくしないよう、２πを引いて調整
//	while (diff > M_PI) diff -= static_cast<float>(M_PI) * 2.0f;
//
//	// 角度差が扇形の半分の角度以内なら接触している
//	return fabsf(diff) <= (sAngleWidth / 2.0f);
//}