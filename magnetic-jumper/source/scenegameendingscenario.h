/*********************************************************************/
// * \file   scenegameendingscenario.h
// * \brief  エンディングシナリオクラス
// *
// * \author 鈴木裕稀
// * \date   2025/8/2
 /*********************************************************************/

#pragma once
#include "scenebase.h"


class SceneGameEndingScenario : public SceneBase
{
public:

	static const int ENDING_SCENARIO_MAX = 20; // エンディングシナリオの最大数

	SceneGameEndingScenario(); // コンストラクタ
	virtual ~SceneGameEndingScenario(); // デストラクタ

	void Input() override; // 入力処理
	void Process() override; // 更新処理
	void Draw() override; // 描画処理

protected:
	int _cgBg[ENDING_SCENARIO_MAX]; // 背景画像のID
	int _pageNo; // 現在のページ番号
	int _SHandle; // シーンハンドル
};

