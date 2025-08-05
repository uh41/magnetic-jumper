/*********************************************************************/
//* \file   scenegameclear.h
// * \brief  ゲームクリアクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#pragma once
#include "scenebase.h"
class SceneGameClear : public SceneBase
{
public:
	SceneGameClear();				// コンストラクタ
	virtual ~SceneGameClear();		// デストラクタ

	virtual void Input() override;		// 入力処理
	virtual void Process() override;	// 更新処理
	virtual void Draw() override;		// 描画処理

protected:
	int _cgBg;			// 背景画像のID
	int _SHandle;		// シーンハンドル
	int _step;			// ステップ
	int _stopcnt;		// ステップカウンタ
};

