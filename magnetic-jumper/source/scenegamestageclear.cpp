/*********************************************************************/
// * \file   scenegamestageclear.cpp
// * \brief  ステージクリアクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#include "DxLib.h"
#include "gamepad.h"
#include "gamemain.h"
#include "scenegamemain.h"
#include "scenegamestageclear.h"
#include "scenegamemiddlescenario.h"

// コンストラクタ
SceneGameStageClear::SceneGameStageClear(int stageNo)
{
	_stageNo = stageNo; // ステージ番号を設定
	_cgBg = LoadGraph("res/T_BG.png");		// ステージクリアの背景画像の読み込み
	_SHandle = LoadSoundMem("res/stage_clear_bgm.mp3"); // BGMの読み込み
	PlaySoundMem(_SHandle, DX_PLAYTYPE_LOOP);	// ステージクリアBGMの再生
}

// デストラクタ
SceneGameStageClear::~SceneGameStageClear()
{
	DeleteGraph(_cgBg);		// 背景画像の解放
	StopSoundMem(_SHandle);	// BGMの停止
	DeleteSoundMem(_SHandle); // BGMの解放
}

// 入力処理
void SceneGameStageClear::Input()
{
	//何もしない
}

// 更新処理
void SceneGameStageClear::Process()
{
	if(gPad._trg & PAD_INPUT_1) // ゲームパッドの1番ボタンが押されたら
	{
		SceneBase* scene = nullptr; // シーンのポインタを初期化
		switch(_stageNo) {
			case 1:
			{
				// ステージ1のゲームクリア
				scene = new SceneGameMiddleScenario(1);
				break;
				//case 2:
				//	// ステージ2のゲームクリア
				//	scene = new SceneGameMain(2);
				//	break;
			}
		}
		if(scene != nullptr)
		{
			ChangeScene(scene); // シーンを変更
		}
	}
}

// 描画処理
void SceneGameStageClear::Draw()
{
	DrawGraph(0, 0, _cgBg, FALSE); // 背景画像を描画
}
