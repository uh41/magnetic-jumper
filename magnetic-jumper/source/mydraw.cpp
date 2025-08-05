/*********************************************************************/
// * \file   mydraw.cpp
// * \brief  デバック用
// *
// * \author 鈴木裕稀
// * \date   2025/7/26
/*********************************************************************/

#include "mydraw.h"

//画像の中心で回転して描写する
void _MyDrawModiGraph(MATRIX mView,VECTOR position, float zoom, float angle, int width, int height, int cgHandle, int turn)
{
	//回転×拡縮×平行移動
	MATRIX mRot = MGetRotZ(angle);						// 2Dでx,yを回転させるには、3DならZ軸回転になる
	MATRIX mScale = MGetScale(VGet(zoom, zoom, 1));		//Z方向の倍率は1のまま
	MATRIX mTrans = MGetTranslate(position);			// 平行移動行列を取得
	MATRIX m;											// 行列の初期化
	m = MMult(mRot, mScale);	// 行列の乗算を行う
	m = MMult(m, mTrans);		// 行列の乗算を行う

	m = MMult(m,mView);		// ビュー行列を掛ける

	auto j = 2.0;
	auto k = 0;

	//描画する画像の4つの頂点座標
	VECTOR pos[4] =
	{
		//通常時(左上から右回り)
		VGet(static_cast<float>(- width) / static_cast<float>(j), static_cast<float>(- height) / static_cast<float>(j), static_cast<float>(k)),		// 左上
		VGet(static_cast<float>(  width) / static_cast<float>(j), static_cast<float>(- height) / static_cast<float>(j), static_cast<float>(k)),		// 右上
		VGet(static_cast<float>(  width) / static_cast<float>(j), static_cast<float>(  height) / static_cast<float>(j), static_cast<float>(k)),		// 右下
		VGet(static_cast<float>(- width) / static_cast<float>(j), static_cast<float>(  height) / static_cast<float>(j), static_cast<float>(k)),		// 左下
	};
	if(turn != 0)
	{
		//反転用
		VECTOR posTurn[4] =
		{
			//反転用(右上から左回り)
			VGet(static_cast<float>(  width) / static_cast<float>(j), static_cast<float>(- height) / static_cast<float>(j), static_cast<float>(k)),		// 右上
			VGet(static_cast<float>(- width) / static_cast<float>(j), static_cast<float>(- height) / static_cast<float>(j), static_cast<float>(k)),		// 左上
			VGet(static_cast<float>(- width) / static_cast<float>(j), static_cast<float>(  height) / static_cast<float>(j), static_cast<float>(k)),		// 左下
			VGet(static_cast<float>(  width) / static_cast<float>(j), static_cast<float>(  height) / static_cast<float>(j), static_cast<float>(k)),		// 右下
		};
		//反転時はposTurnの値をposにコピー
		for(int i = 0; i < 4; i++)
		{
			pos[i] = posTurn[i]; // posTurnの値をposにコピー
		}
	}


	//4つの頂点座標全てに行列をかけて変換する
	for(int i = 0; i < 4; i++)
	{
		pos[i] = VTransform(pos[i], m); // 行列を掛ける
	}
	//変換した座標で描画する
	DrawModiGraph(
		static_cast<int>(pos[0].x), static_cast<int>(pos[0].y),		//pos[0]は左上
		static_cast<int>(pos[1].x), static_cast<int>(pos[1].y),		//pos[1]は右上
		static_cast<int>(pos[2].x), static_cast<int>(pos[2].y),		//pos[2]は右下
		static_cast<int>(pos[3].x), static_cast<int>(pos[3].y),		//pos[3]は左下
		cgHandle, true);											// 画像の自由変形描画
}


void MyDrawModiGraph(MATRIX mView, VECTOR position, float zoom, float angle, int width, int height, int cgHandle)
{
	//左右反転しない
	_MyDrawModiGraph(mView, position, zoom, angle, width, height, cgHandle, 0);	// 画像を拡大・縮小・回転して描写する
}

void MyDrawTurnModiGraph(MATRIX mView, VECTOR position, float zoom, float angle, int width, int height, int cgHandle)
{
	_MyDrawModiGraph(mView, position, zoom, angle, width, height, cgHandle, 1);	// 画像を拡大・縮小・回転して描写する(左右反転版)
}

//4点を指定して四角を描く
void MyDraw4PointBox(MATRIX mView, VECTOR pos[4], unsigned int Color, int FillFlag)
{
	MATRIX m = mView; // ビュー行列をコピー

	//4つの頂点座標全てに行列をかけて変換する
	for(int i = 0; i < 4; i++)
	{
		pos[i] = VTransform(pos[i], m); // 行列を掛ける
	}

	//塗りつぶしか?
	if(FillFlag == 0)
	{
		//変換した座標で、線で四角を描画する
		DrawLine(
			static_cast<int>(pos[0].x), static_cast<int>(pos[0].y),		//pos[0]は左上
			static_cast<int>(pos[1].x), static_cast<int>(pos[1].y),		//pos[1]は右上
			Color);														// カラー
		DrawLine(
			static_cast<int>(pos[1].x), static_cast<int>(pos[1].y),		//pos[1]は右上
			static_cast<int>(pos[3].x), static_cast<int>(pos[3].y),		//pos[3]は右下
			Color);														// カラー
		DrawLine(
			static_cast<int>(pos[3].x), static_cast<int>(pos[3].y),		//pos[3]は右下
			static_cast<int>(pos[2].x), static_cast<int>(pos[2].y),		//pos[2]は左下
			Color);														// カラー
		DrawLine(
			static_cast<int>(pos[2].x), static_cast<int>(pos[2].y),		//pos[2]は左下
			static_cast<int>(pos[0].x), static_cast<int>(pos[0].y),		//pos[0]は左上
			Color);														// カラー
	}
	else
	{
		//変換した座標で、三角形2つを描画する
		DrawTriangle(
			static_cast<int>(pos[0].x), static_cast<int>(pos[0].y),		//pos[0]は左上
			static_cast<int>(pos[1].x), static_cast<int>(pos[1].y),		//pos[1]は右上
			static_cast<int>(pos[2].x), static_cast<int>(pos[2].y),		//pos[2]は右下
			Color, FillFlag);											// 塗りつぶし
		DrawTriangle(
			static_cast<int>(pos[0].x), static_cast<int>(pos[0].y),		//pos[0]は左上
			static_cast<int>(pos[2].x), static_cast<int>(pos[2].y),		//pos[2]は右下
			static_cast<int>(pos[3].x), static_cast<int>(pos[3].y),		//pos[3]は左下
			Color, FillFlag);											// 塗りつぶし
	}
}

//矩形を描く
void MyDrawBox(MATRIX mView, int x1, int y1, int x2, int y2, unsigned int Color, int FillFlag)
{
	VECTOR pos[4] =
	{
		VGet(static_cast<float>(x1),		static_cast<float>(y1),			0.0f),		// 左上
		VGet(static_cast<float>(x2) - 1.0f,	static_cast<float>(y1),			0.0f),		// 右上
		VGet(static_cast<float>(x1),		static_cast<float>(y2) - 1.0f,	0.0f),		// 左下
		VGet(static_cast<float>(x2) - 1.0f,	static_cast<float>(y2) - 1.0f,  0.0f),		// 右下
	};
	MyDraw4PointBox(mView, pos, Color, FillFlag); // 4点を指定して四角を描く
}
