/*********************************************************************/
// * \file   scenegameclear.cpp
// * \brief  ゲームクリアクラス
// *
// * \author 鈴木裕稀
// * \date   2025/8/2
 /*********************************************************************/

#include "DxLib.h"
#include "gamepad.h"
#include "gamemain.h"
#include "sceneinit.h"
#include "scenegameclear.h"

extern GamePad gPad; // ゲームパッドの情報

// コンストラクタ
SceneGameClear::SceneGameClear()
{
	_cgBg = LoadGraph("res/GameClear.png");		// ゲームクリアの背景画像の読み込み
	_SHandle = LoadSoundMem("res/game_over_bgm.mp3"); // BGMの読み込み
	PlaySoundMem(_SHandle, DX_PLAYTYPE_LOOP);	// ゲームオーバーBGMの再生
	_step = 0; // ステップの初期化
	_stopcnt = 0; // ←追加
}

// デストラクタ
SceneGameClear::~SceneGameClear()
{
	DeleteGraph(_cgBg);		// 背景画像の解放
}

// 入力処理
void SceneGameClear::Input()
{
	//何もしない
}

// 更新処理
void SceneGameClear::Process()
{
	switch (_step)
	{
		case 0:
		{
			// ボタンが押されたらフェードアウト開始
			if (gPad._trg & PAD_INPUT_1)
			{
				ColorFadeOut(0, 0, 0, 60); // 60フレームでフェードアウト
				_step++;
			}
		}
		break;
		case 1:
		{
			// フェードアウト中
			if (IsColorFade() == 0) // フェードアウトが終了したら
			{
				_stopcnt = 0; // ステップカウンタを60秒に設定
				_step++; // ステップを進める
			}
		}
		break;
		case 2:
		{
			//待機処理
			_stopcnt++; // ステップカウンタを進める
			if(_stopcnt >= 60) // 60フレーム経過したら
			{
				// タイトルシーンに遷移
				SceneBase* scene = new SceneInit(); // タイトルシーンを生成
				ChangeScene(scene); // シーンを変更
			}
		}
		break;
	}
}

// 描画処理
void SceneGameClear::Draw()
{
	DrawGraph(0, 0, _cgBg, TRUE); // 背景画像を描画
}