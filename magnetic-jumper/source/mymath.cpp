/*********************************************************************/
// * \file   mymath.cpp
// * \brief  当たり判定用の実装
// *
// * \author 鈴木裕稀
// * \date   2025/7/26
 /*********************************************************************/

// 独自計算ライブラリ
#include "mymath.h"

// radian→degree
float DegToRad(float deg)
{
	return deg * static_cast<float>(PI) / 180.0f;		// 角度をdegreeからradianに変換
}

// degree→radian
float RadToDeg(float rad)
{
	return rad * 180.0f / static_cast<float>(PI);		// 角度をradianからdegreeに変換
}

// 当たり判定用。2つのboxが当たったかを判定
// 当たっていたら1, 当たっていなかったら0を返す
int IsHitBox(
	int x1, int y1, int w1, int h1,		// ひとつめのbox 左上(x,y), 大きさw,h
	int x2, int y2, int w2, int h2		// ふたつめのbox 左上(x,y), 大きさw,h
) {
	if (x1 < x2 + w2 && x2 < x1 + w1		// x方向の判定
		&& y1 < y2 + h2 && y2 < y1 + h1		// y方向の判定
		)
	{
		// 2つのboxは当たっている
		return 1;
	}

	// 2つのboxは当たっていない
	return 0;
}


// 当たり判定用。2つの円が当たったかを判定
// 当たっていたら1, 当たっていなかったら0を返す
int IsHitCircle(
	int x1, int y1, int r1,		// ひとつめのcircle 中心(x,y), 半径r
	int x2, int y2, int r2		// ふたつめのcircle 中心(x,y), 半径r
) {
	int w, h, r;
	w = x1 - x2;
	h = y1 - y2;
	r = r1 + r2;
	if (r * r > w * w + h * h)
    {
		return 1;
	}
	return 0;
}

static bool IsLineIntersect(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4) 
{
	float s1_x = x2 - x1, s1_y = y2 - y1;                   // 直線1のベクトル
	float s2_x = x4 - x3, s2_y = y4 - y3;                   // 直線2のベクトル
	float d = (-s2_x * s1_y + s1_x * s2_y);                 // 直線1と直線2のベクトルの外積
	if (d == 0) return false;                               // 平行
	float s = (-s1_y * (x1 - x3) + s1_x * (y1 - y3)) / d;   // 直線1のパラメータ
	float t = (s2_x * (y1 - y3) - s2_y * (x1 - x3)) / d;    // 直線2のパラメータ
	return (s >= 0 && s <= 1 && t >= 0 && t <= 1);          // 交差しているか
}

// 点が矩形内か
static bool IsPointInRect(float px, float py, float rx, float ry, float rw, float rh)
{
	return (px >= rx && px <= rx + rw && py >= ry && py <= ry + rh); // 点が矩形内にあるか
}

bool IsHitLineRect(float x1, float y1, float x2, float y2, float rx, float ry, float rw, float rh)
{
	// 端点が矩形内
	if (IsPointInRect(x1, y1, rx, ry, rw, rh) || IsPointInRect(x2, y2, rx, ry, rw, rh)) return true;
	// 矩形の4辺との交差
	float left = rx, right = rx + rw, top = ry, bottom = ry + rh;
	if (IsLineIntersect(x1, y1, x2, y2, left, top, right, top)) return true;        // 上辺
	if (IsLineIntersect(x1, y1, x2, y2, right, top, right, bottom)) return true;    // 右辺
	if (IsLineIntersect(x1, y1, x2, y2, right, bottom, left, bottom)) return true;  // 下辺
	if (IsLineIntersect(x1, y1, x2, y2, left, bottom, left, top)) return true;      // 左辺
	return false;
}

// 当たり判定用。円と矩形が当たったかを判定
// 当たっていたら1, 当たっていなかったら0を返す
int IsHitBoxCircle(
	int cx, int cy, int r,			// circle 中心(cx,cy), 半径r
	int x, int y, int w, int h	    // 左上(x,y), 大きさw,h
) {
	// 円の中心から矩形までの最短距離を計算
	int close_x = cx; // 円の中心のx座標
	int close_y = cy; // 円の中心のy座標
	// 円の中心のx座標が矩形の範囲内にあるかチェック
	if(cx < x)
    {
		close_x = x; // 矩形の左端に近い
	}
	else if(cx > x + w) 
    {
		close_x = x + w; // 矩形の右端に近い
	}
	// 円の中心のy座標が矩形の範囲内にあるかチェック
	if(cy < y)
    {
		close_y = y; // 矩形の上端に近い
	}
	else if(cy > y + h)
    {
		close_y = y + h; // 矩形の下端に近い
	}
	// 円の中心と最短点との距離を計算
	int dx = cx - close_x; // 円の中心のx座標と最短点のx座標の差
	int dy = cy - close_y; // 円の中心のy座標と最短点のy座標の差
	// 距離が半径以下なら当たっている
	if(dx * dx + dy * dy <= r * r) 
    {
		return 1;
	}
	return 0;
}

constexpr auto TwoPI = PI * 2.0f;   // 2π
constexpr auto PIOver2 = PI / 2.0f; // PI/2

// イージング
float EasingLinear(float cnt, float start, float end, float frames)
{
    return (end - start) * cnt / frames + start;
}
float EasingInQuad(float cnt, float start, float end, float frames) 
{
    cnt /= frames;
    return (end - start) * cnt * cnt + start;
}
float EasingOutQuad(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    return -(end - start) * cnt * (cnt - 2) + start;
}
float EasingInOutQuad(float cnt, float start, float end, float frames) 
{
    cnt /= static_cast<float>(frames / 2.0);
    if (cnt < 1) 
    {
        return static_cast<float>((end - start) / 2.0 * cnt * cnt + start);
    }
    cnt--;
    return static_cast<float>(- (end - start) / 2.0 * (cnt * (cnt - 2) - 1) + start);
}
float EasingInCubic(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    return (end - start) * cnt * cnt * cnt + start;
}
float EasingOutCubic(float cnt, float start, float end, float frames) {
    cnt /= frames;
    cnt--;
    return (end - start) * (cnt * cnt * cnt + 1) + start;
}
float EasingInOutCubic(float cnt, float start, float end, float frames)
{
    cnt /= static_cast<float>(frames / 2.0);
    if (cnt < 1)
    {
        return static_cast<float>((end - start) / 2.0 * cnt * cnt * cnt + start);
    }
    cnt -= 2;
    return static_cast<float>((end - start) / 2.0 * (cnt * cnt * cnt + 2) + start);
}
float EasingInQuart(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    return (end - start) * cnt * cnt * cnt * cnt + start;
}
float EasingOutQuart(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    cnt--;
    return -(end - start) * (cnt * cnt * cnt * cnt - 1) + start;
}
float EasingInOutQuart(float cnt, float start, float end, float frames) 
{
    cnt /= static_cast<float>(frames / 2.0);
    if (cnt < 1)
    {
        return static_cast<float>((end - start) / 2.0 * cnt * cnt * cnt * cnt + start);
    }
    cnt -= 2;
    return static_cast<float>(- (end - start) / 2.0 * (cnt * cnt * cnt * cnt - 2) + start);
}
float EasingInQuint(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    return (end - start) * cnt * cnt * cnt * cnt * cnt + start;
}
float EasingOutQuint(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    cnt--;
    return (end - start) * (cnt * cnt * cnt * cnt * cnt + 1) + start;
}
float EasingInOutQuint(float cnt, float start, float end, float frames) 
{
    cnt /= static_cast<float>(frames / 2.0);
    if (cnt < 1)
    {
        return static_cast<float>((end - start) / 2.0 * cnt * cnt * cnt * cnt * cnt + start);
    }
    cnt -= 2;
    return static_cast<float>((end - start) / 2.0 * (cnt * cnt * cnt * cnt * cnt + 2) + start);
}
float EasingInSine(float cnt, float start, float end, float frames)
{
    return static_cast<float>(- (end - start) * cos(cnt / frames * (PIOver2)) + end + start);
}
float EasingOutSine(float cnt, float start, float end, float frames)
{
    return static_cast<float>((end - start) * sin(cnt / frames * PIOver2) + start);
}
float EasingInOutSine(float cnt, float start, float end, float frames) 
{
    return static_cast<float>(- (end - start) / 2.0 * (cos(PI * cnt / frames) - 1) + start);
}
float EasingInExpo(float cnt, float start, float end, float frames)
{
    return static_cast<float>((end - start) * pow(2.0, 10 * (cnt / frames - 1)) + start);
}
float EasingOutExpo(float cnt, float start, float end, float frames)
{
    return static_cast<float>((end - start) * (-pow(2.0, -10 * cnt / frames) + 1) + start);
}
float EasingInOutExpo(float cnt, float start, float end, float frames)
{
    cnt /= static_cast<float>(frames / 2.0);
    if (cnt < 1) 
    {
        return static_cast<float>((end - start) / 2.0 * pow(2.0, 10 * (cnt - 1)) + start);
    }
    cnt--;
    return static_cast<float>((end - start) / 2.0 * (-pow(2.0, -10 * cnt) + 2) + start);
}
float EasingInCirc(float cnt, float start, float end, float frames)
{
    cnt /= frames;
    return static_cast<float>(- (end - start) * (sqrt(1 - cnt * cnt) - 1) + start);
}
float EasingOutCirc(float cnt, float start, float end, float frames) 
{
    cnt /= frames;
    cnt--;
    return static_cast<float>((end - start) * sqrt(1 - cnt * cnt) + start);
}
float EasingInOutCirc(float cnt, float start, float end, float frames)
{
    cnt /= static_cast<float>(frames / 2.0);
    if (cnt < 1)
    {
        return static_cast<float>(- (end - start) / 2.0 * (sqrt(1 - cnt * cnt) - 1) + start);
    }
    cnt -= 2;
    return static_cast<float>((end - start) / 2.0 * (sqrt(1 - cnt * cnt) + 1) + start);
}


// 範囲内を返す
float Clamp(float min_n, float max_n, float n)
{
    if (n <= min_n) { return min_n; }
    if (n >= max_n) { return max_n; }
    return n;
}

