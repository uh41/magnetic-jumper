/*********************************************************************/
// * \file   scenegametitle.cpp
// * \brief  タイトルクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/30
 /*********************************************************************/

#include "DxLib.h" // DXライブラリ
#include "winmain.h" // WinMainの定義
#include "gamemain.h"
#include "gamepad.h"
#include "scenegametitle.h"
#include "scenegameopeningscenario.h"

//SceneBase* gScene; // 現在のシーン

//コンストラクト
SceneGameTitle::SceneGameTitle()
{
	_cgBg = LoadGraph("res/title.png");				// 背景画像の読み込み
	_step = 0;										// 初期化ステップの初期化
	_SHandle = LoadSoundMem("res/title_bgm.mp3");	// BGMの読み込み
	PlaySoundMem(_SHandle, DX_PLAYTYPE_LOOP);		// タイトルBGMの再生
}

//デストラクタ
SceneGameTitle::~SceneGameTitle()
{
	DeleteGraph(_cgBg);			// 背景画像の解放
	StopSoundMem(_SHandle);		// BGMの停止
	DeleteSoundMem(_SHandle);	// BGMの解放
}

//入力処理
void SceneGameTitle::Input()
{
	//何もしない
}

//更新処理
void SceneGameTitle::Process()
{
	//ステップごとの処理
	switch (_step)
	{
		case 0:
		{
			//フェードイン開始
			ColorFadeIn(60);		// 60フレームでフェードイン
			_step++;				// ステップを進める
		}
		break;
		case 1:
		{
			//フェードイン中
			if (IsColorFade() == 0)
			{
				//フェードイン終了
				_step++;	// ステップを進める
			}
		}
		break;
		case 2:
		{
			//通常処理
			if(gPad._trg & PAD_INPUT_1) // ゲームパッドの1番ボタンが押されたら
			{
				SceneBase* scene = new SceneGameOpeningScenario();		// シーンをゲームオープニングシナリオに切り替え
				ChangeScene(scene);										// シーンを変更
			}
		}
		break;
	}
}

//描画処理
void SceneGameTitle::Draw()
{
	DrawGraph(0, 0, _cgBg, TRUE); // 背景画像を描画
}