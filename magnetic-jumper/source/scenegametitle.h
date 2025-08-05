/*********************************************************************/
//* \file   scenegametitle.h
// * \brief  タイトルクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/30
 /*********************************************************************/

#pragma once
#include "scenebase.h"

class SceneGameTitle : public SceneBase
{
public:
	SceneGameTitle();				// コンストラクタ
	virtual ~SceneGameTitle();		// デストラクタ

	virtual void Input() override;		// 入力処理
	virtual void Process() override;	// 更新処理
	virtual void Draw() override;		// 描画処理

private:
	int _cgBg;		// 背景画像のID
	int _step;		// 初期化ステップ
	int _SHandle;	// シーンハンドル
};

