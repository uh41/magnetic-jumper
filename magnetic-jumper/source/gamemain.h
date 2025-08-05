/*********************************************************************/
// * \file   gamemain.h
// * \brief  sceneの呼び出し
// *
// * \author 鈴木裕稀
// * \date   2025/7/26
 /*********************************************************************/

#pragma once
#include "scenebase.h"
#include "gamepad.h" 

extern GamePad gPad;				// ゲームパッドの情報

void ChangeScene(SceneBase* scene);						// シーンを変更する関数
void ColorMask(int colorR, int colorG, int colorB, int colorA);		// カラーマスクを設定する関数

//指定の色にフェードアウト(カラーマスク使用, alph=255にする)
void ColorFadeOut(int colorR, int colorG, int colorB, int frames); // 指定の色にフェードアウトする関数

//現在のカラーマスクからフェードイン(カラーマスク使用, alph=0にする)
void ColorFadeIn(int frames); // 現在のカラーマスクからフェードインする関数

//フェードインアウトは終了したか？
//戻り値: 1 = フェード中, 0 = フェード終了(もしくは開始前)
int IsColorFade(); // フェードインアウトが終了したかを確認する関数


void GameMain();					// ゲームのメインループを実行する関数


