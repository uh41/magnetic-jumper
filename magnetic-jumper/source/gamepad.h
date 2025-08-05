/*********************************************************************/
//* \file   gamepad.h
// * \brief  ゲームパッドの入力を取得
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#pragma once	// .hの先頭に記述。#includeでこのファイルを何度読み込みしても、1度しか読み込まない
constexpr auto	MUTIPAD_MAX = 17;	// 最大で、パッド16個＋キーボードの17個

class GamePad 
{
public:
	GamePad();			// コンストラクタ
	virtual ~GamePad();	// デストラクタ

	virtual void Input();		// 入力更新

public:
	// キーボード＆ゲームパッド1のどちらでも使える場合
	int _key;			// キー入力の情報
	int _trg;			// トリガ入力の情報
	int _rel;			// リリース入力の情報

	// 複数ゲームパッド用の場合
	struct MULTIPAD {
		int _key;			// キー入力の情報
		int _trg;			// トリガ入力の情報
		int _rel;			// リリース入力の情報
	};

	MULTIPAD	_m[MUTIPAD_MAX];

};

