/*********************************************************************/
// * \file   scenegamemain.h
// * \brief  ゲームメインクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/29
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include "mapdata.h"
#include "camera.h"
#include "Player.h"
#include "Enemy.h"
#include "Item.h"
#include "TiledMap.h"
#include "TiledJson.h"


class SceneGameMain : public SceneBase
{
public:
	SceneGameMain(int stageNo);					// コンストラクタ
	virtual ~SceneGameMain();			// デストラクタ

	virtual void Input() override;		// 入力処理
	virtual void Process() override;	// 更新処理
	virtual void Draw() override;		// 描画処理

	int _gGameCnt;		// ゲームのカウント

protected:
	int _cgBg;			// 背景画像のID
	int _SHandle;		// シーンハンドル
	int _stageNo;		// ステージ番号
	int _gNewScene;		// 次のシーンのポインタ

	int bgSize_w;	// 背景の幅
	int bgSize_h;	// 背景の高さ

	Player* player;		// プレイヤーのインスタンス
	Enemy* enemy;		// 敵のインスタンス
	Item* item;			// アイテムのインスタンス
	MapData* _mapData;	// マップデータ
	Camera _camera;	// カメラのインスタンス
};

