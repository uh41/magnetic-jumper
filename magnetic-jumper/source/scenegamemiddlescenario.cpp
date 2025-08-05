/*********************************************************************/
// * \file   scenegamemiddlescenario.cpp
// * \brief  中間シナリオクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/30
 /*********************************************************************/

#include "scenegamemiddlescenario.h"
#include "gamemain.h"
#include "scenegamemain.h"
#include "gamepad.h"
#include "DxLib.h"

// コンストラクタ
SceneGameMiddleScenario::SceneGameMiddleScenario(int stageNo)
{
	_cgBg[0] = LoadGraph("res/Middle/Mid1.png");		// シナリオ1の背景画像の読み込み
	_cgBg[1] = LoadGraph("res/Middle/Mid2.png");		// シナリオ2の背景画像の読み込み
	_cgBg[2] = LoadGraph("res/Middle/Mid3.png");		// シナリオ3の背景画像の読み込み
	_cgBg[3] = LoadGraph("res/Middle/Mid4.png");		// シナリオ4の背景画像の読み込み
	_cgBg[4] = LoadGraph("res/Middle/Mid5.png");		// シナリオ5の背景画像の読み込み
	_cgBg[5] = LoadGraph("res/Middle/Mid6.png");		// シナリオ6の背景画像の読み込み
	_cgBg[6] = LoadGraph("res/Middle/Mid7.png");		// シナリオ7の背景画像の読み込み
	_cgBg[7] = LoadGraph("res/Middle/Mid8.png");		// シナリオ8の背景画像の読み込み
	_cgBg[8] = LoadGraph("res/Middle/Mid9.png");		// シナリオ9の背景画像の読み込み
	_cgBg[9] = LoadGraph("res/Middle/Mid10.png");		// シナリオ10の背景画像の読み込み


	_pageNo = 0; // 現在のページ番号を初期化

	// BGMの読み込みと再生
	_SHandle = LoadSoundMem("res/middle_scenario_bgm.mp3"); // BGMの読み込み
	PlaySoundMem(_SHandle, DX_PLAYTYPE_LOOP); // 中間シナリオBGMの再生
}

// デストラクタ
SceneGameMiddleScenario::~SceneGameMiddleScenario()
{
	for(int i = 0; i < MIDDLE_SCENARIO_MAX; i++)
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
void SceneGameMiddleScenario::Input()
{
	// 何もしない
}

// 更新処理
void SceneGameMiddleScenario::Process()
{
	if(gPad._trg & PAD_INPUT_1) // ゲームパッドの1番ボタンが押されたら
	{
		if(_pageNo < MIDDLE_SCENARIO_MAX - 1) // 最大ページ数を超えたら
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
void SceneGameMiddleScenario::Draw()
{
	if(_pageNo < 0 || _pageNo >= MIDDLE_SCENARIO_MAX)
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
