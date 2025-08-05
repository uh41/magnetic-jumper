/*********************************************************************/
// * \file   TiledMap.h
// * \brief  TiledMapのクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/25
/*********************************************************************/

#pragma once
#include <vector>
#include "TiledTileset.h"
#include "TiledLayer.h"

namespace tiled
{
	class TiledMap
	{
	public:
		TiledMap()
		{
			width = 0;			// マップの幅
			height = 0;			// マップの高さ
			tilewidth = 0;		// タイルの幅
			tileheight = 0;		// タイルの高さ
		}
		virtual ~TiledMap() {}

		int width;			// マップの幅
		int height;			// マップの高さ

		int tilewidth;		// タイルの幅
		int tileheight;		// タイルの高さ

		std::vector<TiledLayer> layers;	// タイルセットのリスト
		std::vector<TiledTileset> tilesets;		// レイヤーのリスト
	};
}
