/*********************************************************************/
// * \file   scenegameopeningscenario.cpp
// * \brief  オープニングシナリオクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/29
 /*********************************************************************/

#include "DxLib.h"
#include "gamepad.h"
#include "gamemain.h"
#include "scenegameopeningscenario.h"
#include "scenegamemain.h"

// コンストラクタ
SceneGameOpeningScenario::SceneGameOpeningScenario()
{
	_cgBg[0] = LoadGraph("res/Opening/Op1.png");		// シナリオ1の背景画像の読み込み
	_cgBg[1] = LoadGraph("res/Opening/Op2.png");		// シナリオ2の背景画像の読み込み
	_cgBg[2] = LoadGraph("res/Opening/Op3.png");		// シナリオ3の背景画像の読み込み
	_cgBg[3] = LoadGraph("res/Opening/Op4.png");		// シナリオ4の背景画像の読み込み
	_cgBg[4] = LoadGraph("res/Opening/Op5.png");		// シナリオ5の背景画像の読み込み
	_cgBg[5] = LoadGraph("res/Opening/Op6.png");		// シナリオ6の背景画像の読み込み
	_cgBg[6] = LoadGraph("res/Opening/Op7.png");		// シナリオ7の背景画像の読み込み
	_cgBg[7] = LoadGraph("res/Opening/Op8.png");		// シナリオ8の背景画像の読み込み
	_cgBg[8] = LoadGraph("res/Opening/Op9.png");		// シナリオ9の背景画像の読み込み
	_cgBg[9] = LoadGraph("res/Opening/Op10.png");		// シナリオ10の背景画像の読み込み
	_cgBg[10] = LoadGraph("res/Opening/Op11.png");		// シナリオ11の背景画像の読み込み
	_cgBg[11] = LoadGraph("res/Opening/Op12.png");		// シナリオ12の背景画像の読み込み
	_cgBg[12] = LoadGraph("res/Opening/Op13.png");		// シナリオ13の背景画像の読み込み
	_cgBg[13] = LoadGraph("res/Opening/Op14.png");		// シナリオ14の背景画像の読み込み
	_cgBg[14] = LoadGraph("res/Opening/Op15.png");		// シナリオ15の背景画像の読み込み
	_cgBg[15] = LoadGraph("res/Opening/Op16.png");		// シナリオ16の背景画像の読み込み
	_cgBg[16] = LoadGraph("res/Opening/Op17.png");		// シナリオ17の背景画像の読み込み
	_cgBg[17] = LoadGraph("res/Opening/Op18.png");		// シナリオ18の背景画像の読み込み
	_cgBg[18] = LoadGraph("res/Opening/Op19.png");		// シナリオ19の背景画像の読み込み
	_cgBg[19] = LoadGraph("res/Opening/Op20.png");		// シナリオ20の背景画像の読み込み
							   
	_pageNo = 0; // 現在のページ番号を初期化

	_SHandle = LoadSoundMem("res/scenario_bgm.mp3");	// BGMの読み込み
	PlaySoundMem(_SHandle, DX_PLAYTYPE_LOOP);			// シナリオBGMの再生
}

// デストラクタ
SceneGameOpeningScenario::~SceneGameOpeningScenario()
{
	for (int i = 0; i < SCENARIO_MAX; i++)
	{
		if(_cgBg[i] != -1)			// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_cgBg[i]); // 背景画像の解放
		}
	}
	StopSoundMem(_SHandle);		// BGMの停止
	DeleteSoundMem(_SHandle);	// BGMの解放
}

// 入力処理
void SceneGameOpeningScenario::Input()
{
	// 何もしない
}

// 更新処理
void SceneGameOpeningScenario::Process()
{
	if (gPad._trg & PAD_INPUT_1) // ゲームパッドの1番ボタンが押されたら
	{
		if (_pageNo < SCENARIO_MAX -1) // 最大ページ数を超えたら
		{
			_pageNo++; // ページ番号を進める
		}
		else
		{
		
			SceneBase* scene = new SceneGameMain(1); // タイトルシーンを生成
			ChangeScene(scene); // シーンを変更
		}
	}
}

// 描画処理
void SceneGameOpeningScenario::Draw()
{
	if(_pageNo < 0 || _pageNo >= SCENARIO_MAX)
	{
		printf("Error: _pageNo is out of range. _pageNo = %d\n", _pageNo);
		return;
	}

	if(_cgBg[_pageNo] == -1)
	{
		printf("Error: _cgStory[%d] is not loaded properly.\n", _pageNo);
		return;
	}

	DrawGraph(0, 0, _cgBg[_pageNo], FALSE); // 背景画像を描画
	//DrawFormatString(600, 650, GetColor(255, 255, 0), "ページ %d / %d", _pageNo + 1, SCENARIO_MAX); // 黄色で中央下部に表示
}