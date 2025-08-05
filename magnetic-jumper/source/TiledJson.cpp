/*********************************************************************/
// * \file   TiledJson.cpp
// * \brief  TiledJsonを読み込み
// *
// * \author 鈴木裕稀
// * \date   2025/8/2
/*********************************************************************/


#include <string>
#include <fstream>
#include "nlohmann/json.hpp"
#include "TiledMap.h"

namespace tiled
{
	void SetTiledLayer(TiledMap& tiledMap, const nlohmann::json layers);							 // レイヤーの設定
	void SetTiledTileset(TiledMap& tiledMap, const nlohmann::json tilesets, const std::string path); // タイルセットの設定

	TiledMap* CreateMapData(const std::string path,const std::string jsonName)
	{
		std::ifstream file(path + jsonName);
		nlohmann::json json;
		file >> json;

		TiledMap* tiledMap = new TiledMap();

		// チェックを追加
		json.at("width").get_to(tiledMap->width);
		json.at("height").get_to(tiledMap->height);
		json.at("tilewidth").get_to(tiledMap->tilewidth);
		json.at("tileheight").get_to(tiledMap->tileheight);

		SetTiledLayer(*tiledMap, json.at("layers"));
		SetTiledTileset(*tiledMap, json.at("tilesets"), path);

		return tiledMap;
	}

	void SetTiledLayer(TiledMap& tiledMap, const nlohmann::json layers)
	{
		//配列は範囲for文で処理できる
		for(auto& layer : layers)
		{
			//layer[]に"data"があるか?
			if(layer.find("data") != layer.end())
			{
				//マップ配列があるレイヤー
				TiledLayer* tiledLayer = new TiledLayer(); // TiledLayerのインスタンスを生成

				layer.at("width").get_to(tiledLayer->width);	// レイヤーの幅
				layer.at("height").get_to(tiledLayer->height);	// レイヤーの高さ

				nlohmann::json data = layer.at("data"); // レイヤーのデータを取得

				//基本型の配列は直接値になる
				for(auto& value : data)
				{
					tiledLayer->data.push_back(value); // レイヤーのデータを追加
				}

				//カスタムプロパティ対応
				if (layer.find("properties") != layer.end())
				{
					//カスタムプロパティがあった
					nlohmann::json properties = layer.at("properties");		// カスタムプロパティを取得
					for (auto& property : properties)
					{
						std::string name; // プロパティ名
						property.at("name").get_to(name); // プロパティ名を取得

						if (name == "layerNo")
						{
							property.at("value").get_to(tiledLayer->layerNo);// レイヤー番号を取得
						}
					}
				}

				tiledMap.layers.push_back(*tiledLayer); // TiledMapにレイヤーを追加

				delete tiledLayer; // TiledLayerのインスタンスを削除
			}
		}
	}

	void SetTiledTileset(TiledMap& tiledMap, const nlohmann::json tilesets, const std::string path)
	{
		//配列は範囲for分で処理できる
		for(auto& tileset : tilesets)
		{
			TiledTileset* tiledTileset = new TiledTileset(); // TiledTilesetのインスタンスを生成

			//tilesets[]に"source"があるか?
			if(tileset.find("source") != tileset.end())
			{
				//タイルセットファイルが別にあるので、それを読み込む
				tileset.at("firstgid").get_to(tiledTileset->firstgid); // 最初のgid
				tileset.at("source").get_to(tiledTileset->source); // 画像のパス

				if(!tiledTileset->source.empty())
				{
					//string は + で合成できる
					std::ifstream tilesetFile(path + tiledTileset->source); // タイルセットファイルを読み込む
					nlohmann::json tilesetJson;								// JSONファイルを読み込む
					tilesetFile >> tilesetJson;								// JSONファイルを解析して機械語や内部形式に変換する

					tilesetJson.at("image").get_to(tiledTileset->image);				// 画像の名前
					tilesetJson.at("imagewidth").get_to(tiledTileset->imagewidth);		// 画像の幅
					tilesetJson.at("imageheight").get_to(tiledTileset->imageheight);	// 画像の高さ
					tilesetJson.at("tilewidth").get_to(tiledTileset->tilewidth);		// タイルの幅
					tilesetJson.at("tileheight").get_to(tiledTileset->tileheight);		// タイルの高さ
					tilesetJson.at("tilecount").get_to(tiledTileset->tilecount);		// タイルの数
					tilesetJson.at("columns").get_to(tiledTileset->columns);			// 列数
				}
			}

			//tilesets[]に"image"があるか？
			if(tileset.find("image") != tileset.end())
			{
				//タイルセット情報が含まれているので、それをセットする
				tileset.at("image").get_to(tiledTileset->image); // 画像の名前
				tileset.at("imagewidth").get_to(tiledTileset->imagewidth);		// 画像の幅
				tileset.at("imageheight").get_to(tiledTileset->imageheight);	// 画像の高さ
				tileset.at("tilewidth").get_to(tiledTileset->tilewidth);		// タイルの幅
				tileset.at("tileheight").get_to(tiledTileset->tileheight);		// タイルの高さ
				tileset.at("tilecount").get_to(tiledTileset->tilecount);		// タイルの数
				tileset.at("columns").get_to(tiledTileset->columns);			// 列数
			}

			tiledMap.tilesets.push_back(*tiledTileset); // TiledMapにタイルセットを追加

			delete tiledTileset; // TiledTilesetのインスタンスを削除
		}
	}
}
