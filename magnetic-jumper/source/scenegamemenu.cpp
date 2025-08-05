/*********************************************************************/
// * \file   scenegamemenu.cpp
// * \brief  メニュークラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#include "DxLib.h"
#include "gamemain.h"
#include "scenegamemenu.h"
#include "scenegamemain.h"
#include <vector>
#include <string>

// コンストラクタ
SceneGameMenu::SceneGameMenu()
{
	selectedMenuItem = 0; // 初期選択項目を0に設定

	// メニュー項目の初期化
	GameState = STATE_MENU; // ← ここで GameState を初期化

	// menuItemsメンバ変数に直接代入するよう修正
	menuItems =
	{
		"ゲームスタート",		// ゲーム開始
		"オプション",			// 設定
		"終了"					// 終了
	};
}

// デストラクタ
SceneGameMenu::~SceneGameMenu()
{
	// 特に何もしない
}

// 入力処理
void SceneGameMenu::Input()
{
	switch(GameState)
	{
		case STATE_MENU:
		{
			// DxLibのキー入力を使うよう修正
			if(gPad._trg & PAD_INPUT_UP && selectedMenuItem > 0)
			{
				selectedMenuItem--;
				//WaitTimer(150); // キーのリピート防止
			}
			if(gPad._trg & PAD_INPUT_DOWN && selectedMenuItem < static_cast<int>(menuItems.size()) - 1)
			{
				selectedMenuItem++;
				//WaitTimer(150); // キーのリピート防止
			}
			if(gPad._trg & PAD_INPUT_1)
			{ // Enterキーで決定
				switch(selectedMenuItem) 
				{
					case 0: // ゲームスタート
						StartGame();
						break;
					case 1: // オプション
						ShowOption();
						break;
					case 2: // 終了
						ExitGame();
						break;
				}
			}
		}
	}
}

void SceneGameMenu::StartGame()
{
	GameState = STATE_GAME; // ゲーム開始状態に変更
	SceneBase* scene = new SceneGameMain(1); // シナリオシーンを生成
	ChangeScene(scene); // シーンを変更
}

void SceneGameMenu::ShowOption()
{
	GameState = STATE_OPTION; // オプション状態に変更
	// オプション表示の処理をここに追加
	DxLib_End(); // DxLibの終了処理
}

void SceneGameMenu::ExitGame()
{
	GameState = STATE_EXIT; // 終了状態に変更
	// ゲーム終了の処理をここに追加
	DxLib_End(); // DxLibの終了処理
}

// 更新処理
void SceneGameMenu::Process()
{

}

// 描画処理
void SceneGameMenu::Draw()
{
	// 必ずmenuItemsが空でないかチェックし、STATE_MENU時に描画する
	if (GameState == STATE_MENU && !menuItems.empty())
	{
		for (int i = 0; i < static_cast<int>(menuItems.size()); ++i) 
		{
			int x = 200;
			int y = 200 + i * 50;
			int color = GetColor(255, 255, 255); // 通常の文字色

			if (i == selectedMenuItem)
			{
				color = GetColor(255, 255, 0); // 選択中の文字色を黄色に
				DrawString(x - 30, y, ">>", color); // カーソル表示
			}
			DrawString(x, y, menuItems[i].c_str(), color);
		}
		return;
	}

	switch (GameState)
	{
	case STATE_GAME:
		DrawString(300, 200, "ゲームプレイ中...", GetColor(255, 255, 255));
		break;
	case STATE_OPTION:
		DrawString(300, 200, "オプション画面...", GetColor(255, 255, 255));
		break;
	case STATE_EXIT:
		// DxLib_End()が呼ばれるので、通常ここには来ない
		break;
	}
}

