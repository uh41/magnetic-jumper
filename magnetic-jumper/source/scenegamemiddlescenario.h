/*********************************************************************/
//* \file   scenegamemiddlescenario.h
// * \brief  中間シナリオクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/30
 /*********************************************************************/

#pragma once
#include "scenebase.h"

class SceneGameMiddleScenario :  public SceneBase
{
	static const int MIDDLE_SCENARIO_MAX = 10;	// シナリオの最大数

public:

	SceneGameMiddleScenario(int stageNo); // コンストラクタ
	virtual ~SceneGameMiddleScenario(); // デストラクタ

	virtual void Input() override; // 入力処理
	virtual void Process() override; // 更新処理
	virtual void Draw() override; // 描画処理

protected:
	int _cgBg[MIDDLE_SCENARIO_MAX];	// 背景画像のID
	int _pageNo;				// 現在のページ番号
	int _SHandle;				// シーンハンドル
};

