/*********************************************************************/
// * \file   scenegameendingscenario.cpp
// * \brief  エンディングシナリオクラス
// *
// * \author 鈴木裕稀
// * \date   2025/8/2
 /*********************************************************************/

#include "scenegameendingscenario.h"
#include "scenegameclear.h"
#include "gamemain.h"
#include "gamepad.h"
#include "DxLib.h"

//コンストラクタ
SceneGameEndingScenario::SceneGameEndingScenario()
{
	_cgBg[0] = LoadGraph("res/Ending/ED1.png");				// エンディングシナリオ1の背景画像を読み込み
	_cgBg[1] = LoadGraph("res/Ending/ED2.png");				// エンディングシナリオ2の背景画像を読み込み
	_cgBg[2] = LoadGraph("res/Ending/ED3.png");				// エンディングシナリオ3の背景画像を読み込み
	_cgBg[3] = LoadGraph("res/Ending/ED4.png");				// エンディングシナリオ4の背景画像を読み込み
	_cgBg[4] = LoadGraph("res/Ending/ED5.png");				// エンディングシナリオ5の背景画像を読み込み
	_cgBg[5] = LoadGraph("res/Ending/ED6.png");				// エンディングシナリオ6の背景画像を読み込み
	_cgBg[6] = LoadGraph("res/Ending/ED7.png");				// エンディングシナリオ7の背景画像を読み込み
	_cgBg[7] = LoadGraph("res/Ending/ED8.png");				// エンディングシナリオ8の背景画像を読み込み
	_cgBg[8] = LoadGraph("res/Ending/ED9.png");				// エンディングシナリオ9の背景画像を読み込み
	_cgBg[9] = LoadGraph("res/Ending/ED10.png");				// エンディングシナリオ10の背景画像を読み込み
	_cgBg[10] = LoadGraph("res/Ending/ED11.png");				// エンディングシナリオ11の背景画像を読み込み
	_cgBg[11] = LoadGraph("res/Ending/ED12.png");				// エンディングシナリオ12の背景画像を読み込み
	_cgBg[12] = LoadGraph("res/Ending/ED13.png");				// エンディングシナリオ13の背景画像を読み込み
	_cgBg[13] = LoadGraph("res/Ending/ED14.png");				// エンディングシナリオ14の背景画像を読み込み
	_cgBg[14] = LoadGraph("res/Ending/ED15.png");				// エンディングシナリオ15の背景画像を読み込み
	_cgBg[15] = LoadGraph("res/Ending/ED16.png");				// エンディングシナリオ16の背景画像を読み込み
	_cgBg[16] = LoadGraph("res/Ending/ED17.png");				// エンディングシナリオ17の背景画像を読み込み
	_cgBg[17] = LoadGraph("res/Ending/ED18.png");				// エンディングシナリオ18の背景画像を読み込み
	_cgBg[18] = LoadGraph("res/Ending/ED19.png");				// エンディングシナリオ19の背景画像を読み込み
	_cgBg[19] = LoadGraph("res/Ending/ED20.png");				// エンディングシナリオ20の背景画像を読み込み

	_pageNo = 0;										// 現在のページ番号を初期化
	_SHandle = LoadSoundMem("res/ending_bgm.mp3");		// BGMの読み込み
	PlaySoundMem(_SHandle, DX_PLAYTYPE_LOOP);			// エンディングシナリオBGMの再生
}

// デストラクタ
SceneGameEndingScenario::~SceneGameEndingScenario()
{
	int i;
	// 背景画像の解放
	for (i = 0; i < ENDING_SCENARIO_MAX; i++)
	{
		if(_cgBg[i] != -1) 		// 画像が読み込まれている場合のみ
		{
			DeleteGraph(_cgBg[i]); // 背景画像の解放
		}
	}
	StopSoundMem(_SHandle);		// BGMの停止
	DeleteSoundMem(_SHandle);	// BGMの解放
}

// 入力処理
void SceneGameEndingScenario::Input()
{
	//何もしない
}

// 更新処理
void SceneGameEndingScenario::Process()
{
	if(gPad._trg & PAD_INPUT_1) // ゲームパッドの1番ボタンが押されたら
	{
		if(_pageNo < ENDING_SCENARIO_MAX - 1) // ページ番号が最大値より小さい場合
		{
			_pageNo++; // ページ番号を増加
		}
		else
		{
			SceneBase* scene = new SceneGameClear(); // シーンをゲームメインに変更
			ChangeScene(scene); // シーンを変更
		}
	}
}

// 描画処理
void SceneGameEndingScenario::Draw()
{
	if (_pageNo < 0 || _pageNo >= ENDING_SCENARIO_MAX)
	{
		printf("Error: _pageNo is out of range. _pageNo = %d\n", _pageNo);
		return;
	}

	if (_cgBg[_pageNo] == -1)
	{
		printf("Error: _cgStory[%d] is not loaded properly.\n", _pageNo);
		return;
	}

	DrawGraph(0, 0, _cgBg[_pageNo], FALSE); // 背景画像を描画
	//DrawFormatString(600, 650, GetColor(255, 255, 0), "ページ %d / %d", _pageNo + 1, SCENARIO_MAX); // 黄色で中央下部に表示
}