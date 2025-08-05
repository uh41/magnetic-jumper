/*********************************************************************/
//* \file   scenegamemenu.h
// * \brief  メニュークラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include <vector>
#include <string>

class SceneGameMenu :  public SceneBase
{
	public:
	enum MenuItem
	{
		STATE_MENU,
		STATE_GAME,
		STATE_OPTION,
		STATE_EXIT
	};


	SceneGameMenu();				// コンストラクタ
	virtual ~SceneGameMenu();		// デストラクタ

	virtual void Input() override;		// 入力処理
	virtual void Process() override;	// 更新処理
	virtual void Draw() override;		// 描画処理

	void StartGame();		// ゲーム開始処理
	void ShowOption();		// オプション表示処理
	void ExitGame();		// ゲーム終了処理

protected:
	int selectedMenuItem;	// 選択されているメニュー項目のインデックス

	std::vector<std::string> menuItems;	// メニュー項目のリスト
	int GameState; // 現在のゲーム状態
};

