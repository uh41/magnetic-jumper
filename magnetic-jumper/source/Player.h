#pragma once
#include "Gamepad.h"
#include "DxLib.h"
/*****************************************************************//**
//* \file   player.h
// * \brief  2Dスクロールアクションゲームのプレイヤークラス
// *
// * \author 濱野
// * \date   2025/7/23
//
// * ここに変更したことを記述すること
 /*********************************************************************/



class Player
{
public:
	Player();
	virtual ~Player();
	virtual void Update();      // 更新
	virtual void Init();        // 初期化
	virtual void Draw();        // 描画

	int player_x;               // プレイヤーのX座標
	int player_y;               // プレイヤーのY座標
	int player_w;               // プレイヤーの幅
	int player_h;               // プレイヤーの高さ
	int player_hp;              // プレイヤーのHP
	int player_maxhp;           // プレイヤーの最大HP
	int player_arrow;           // プレイヤーの向き　（-1:左、1:右）
	int motId;                  // モーションID
	int motcnt;                 // モーションカウンタ
	int animcnt;                // アニメーションカウンタ
	int score;                  // スコア
	int speed;                  // 移動速度
	int jumpHeight;             // ジャンプの高さ
	int useGravity;             // 重力を使用するかどうか
	int gravity;                // 重力の値
	int stand;                  // 立ち状態かどうか
	int respawn_x;              // リスポーン位置のX座標
	int respawn_y;              // リスポーン位置のY座標
	int player_img;             // プレイヤー画像	
	int player_nodamagecnt;     // 無敵カウント
	//--------------------------------------------------　　　　ダッシュ関連
	
	bool isDashing = false;     // ダッシュ中か
	int dashCount = 0;          // ダッシュ残りフレーム
	int dashSpeed = 19;         // ダッシュ速度
	int walkSpeed = 1;          // 通常移動速度

	//--------------------------------------------------　　　　ジャンプ関連

	bool isJumping = false;      // ジャンプ中か
	int  player_gravity = 0;     // 重力
	int  ground_y = 400;         // 地面のY座標

	//--------------------------------------------------　　　　プレイヤーのあたり判定

	int player_hitx =  -8;       //当たりのX
	int player_hity = -16;       //........Y
	int player_hitw = 180;       //.......幅
	int player_hith = 180;       //.....高さ

	//--------------------------------------------------

	int GetHitBoxLeft()   const { return player_x + player_hitx; }
	int GetHitBoxRight()  const { return player_x + player_hitx + player_hitw; }
	int GetHitBoxTop()    const { return player_y + player_hity; }
	int GetHitBoxBottom() const { return player_y + player_hity + player_hith; }

	void Damage(int dmg) 
	{
		if (player_nodamagecnt == 0) 
		{                              // 無敵でなければ
			player_hp -= dmg;
			player_nodamagecnt = 180; // 3秒間無敵
		}
	}
};



	constexpr int   PT_PLAYER_STAND     = 0;         // プレイヤーのモーションID
	constexpr int	PT_PLAYER_RUN       = 1;
	constexpr int	PT_PLAYER_JUMP      = 2;
	constexpr int   PT_PLAYER_DASH      = 3;
	constexpr int	PT_PLAYER_HIJUMP    = 4;
	constexpr int	PT_PLAYER_ATTACK    = 5;
	constexpr int	PT_PLAYER_HOVERING  = 6;
	constexpr int	PT_PLAYER_DEAD      = 7;


	//extern Player gPlayer; 

