/*********************************************************************/
// * \file   scenegameover.cpp
// * \brief  ゲームオーバークラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#include "DxLib.h"
#include "scenegameover.h"
#include "gamepad.h"
#include "gamemain.h"
#include "scenegamemain.h"



// コンストラクタ
SceneGameOver::SceneGameOver()
{
	_cgBg = LoadGraph("res/gameover.png");				// ゲームオーバーの背景画像の読み込み
	_SHandle = LoadSoundMem("res/game_over_bgm.mp3");	// BGMの読み込み
	PlaySoundMem(_SHandle, DX_PLAYTYPE_LOOP);			// ゲームオーバーBGMの再生
}

// デストラクタ
SceneGameOver::~SceneGameOver()
{
	DeleteGraph(_cgBg);		// 背景画像の解放
	StopSoundMem(_SHandle);	// BGMの停止
	DeleteSoundMem(_SHandle); // BGMの解放
}

// 入力処理
void SceneGameOver::Input()
{
	//何もしない
}

// 更新処理
void SceneGameOver::Process()
{
	if(gPad._trg & PAD_INPUT_1) // ゲームパッドの2番ボタンが押されたら
	{
		SceneBase* scene = new SceneGameMain(1); // シーンをゲームメインに切り替え
		ChangeScene(scene); // シーンを変更
	}
}

// 描画処理
void SceneGameOver::Draw()
{
	DrawGraph(0, 0, _cgBg, FALSE); // 背景画像を描画
}