/*********************************************************************/
// * \file   TiledTileset.h
// * \brief  TiledTilesetのクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/25
/*********************************************************************/

#pragma once
#include <string>

namespace tiled
{
	class TiledTileset
	{
	public:
		TiledTileset()
		{
			firstgid = 0;		// 最初のgid
			imagewidth = 0;		// 画像の幅
			imageheight = 0;	// 画像の高さ
			tilewidth = 0;		// タイルの幅
			tileheight = 0;		// タイルの高さ
			tilecount = 0;		// タイルの数
			columns = 0;		// 列数
		}

		virtual ~TiledTileset() {}

		int firstgid;			// 最初のgid

		std::string source;	// 画像のパス
		std::string image;	// 画像の名前

		int imagewidth;		// 画像の幅
		int imageheight;	// 画像の高さ

		int tilewidth;		// タイルの幅
		int tileheight;		// タイルの高さ

		int tilecount;		// タイルの数
		int columns;		// 列数

	};
}