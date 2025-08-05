/*********************************************************************/
// * \file   TiledLayer.h
// * \brief  TiledLayerのクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/25
/*********************************************************************/

#pragma once
#include <vector>

namespace tiled
{
	class TiledLayer
	{
	public:
		TiledLayer()
		{
			width = 0;			// レイヤーの幅
			height = 0;			// レイヤーの高さ
			layerNo = 0;		// レイヤー番号
		}

		virtual ~TiledLayer() {}

		int width;			// レイヤーの幅
		int height;			// レイヤーの高さ

		int layerNo;		// レイヤー番号

		std::vector<unsigned int> data;	// レイヤーのデータ
	};
}