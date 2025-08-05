/*********************************************************************/
// * \file   mapdata.h
// * \brief  マップデータクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/29
 /*********************************************************************/

#pragma once
#include "DxLib.h"		// DXライブラリのヘッダファイル
#include <vector>		// ベクターを使用するためのヘッダファイル
#include <string>		// 文字列を使用するためのヘッダファイル
#include "TiledMap.h"	// TiledMapのヘッダファイル

class MapData
{
public:
	MapData();			// コンストラクタ
	virtual ~MapData(); // デストラクタ

	void Draw(MATRIX mView);			// マップの描画 
	void DrawLayer(MATRIX mView, const tiled::TiledLayer layer);	// レイヤーの描画

	//当たり判定関連
	int CheckHitMapChip(int x, int y);	// 指定位置のチップが当たり判定ありか？
	int CheckHitChip(int chip_no);		// 指定のチップIDが当たり判定ありか？
	int GetCollisionType(int chip_no);	// 指定のチップIDの当たり判定タイプを取得

	struct HITSLIDE
	{
		int hit;		// 当たっていれば1、当たってなければ0
		int slide_x;	// スライドする方向のX軸
		int slide_y;	// スライドする方向のY軸
	};
	HITSLIDE IsHitBox(int box_x, int box_y, int box_w, int box_h, int move_x, int move_y); //指定のboxがmove_x,move_yに移動していた場合、マップチップに当たるか？

	int HitMapChipInCollision(int l, int t, int r, int b, int chip_no, int x, int y, int& hl, int& ht, int& hr, int& hb); // 指定のチップIDが当たり判定ありか？当たっていれば、当たった位置をhl,ht,hr,hbにセットする

	HITSLIDE PushHitMapChip(int box_x, int box_y, int box_w, int box_h, int move_x, int move_y, int chip_no, int x, int y); // 指定のboxがmove_x,move_yに移動していた場合、マップチップに当たるか？当たっていれば、スライドする方向をslide_x,slide_yにセットする

	bool Load(const std::string path);							// マップデータを読み込む
	void SetMap(tiled::TiledMap* map) { _tiledMap = map; }		// マップをセットする

	//worldのサイズを取得(pixel単位)
	int GetWorldSizeW() { return _tiledMap->tilewidth * _tiledMap->width; }
	int GetWorldSizeH() { return _tiledMap->tileheight * _tiledMap->height; }

private:
	struct TilesetInfo
	{
		const tiled::TiledTileset& tileset; // タイルセットの参照
		const std::vector<int>& cgChip;		// チップ画像の参照
	};

	TilesetInfo GetTilesetInfo(const int gid);										// 指定のgidに対応するタイルセット情報を取得
	bool LoadTileset(const std::string path, const tiled::TiledTileset& tileset);	// タイルセットを読み込む

protected:
	std::vector<std::vector<int>> _cgChipList;	// チップ画像
	tiled::TiledMap* _tiledMap;					// TiledMapのポインタ
};

