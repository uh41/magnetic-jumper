/*********************************************************************/
// * \file   player.cpp
// * \brief  ゲームメインクラス
// *ここに当たり判定を記述すること
// *
// * \author 鈴木裕稀
// * \date   2025/7/30
 /*********************************************************************/

#include "player.h"	
#include "Gamepad.h"
#include "scenegamemain.h"
#include "gamemain.h"
#include "DxLib.h"



Player::Player()
{
}

		
Player::~Player()
{
}
 
void Player::Init()                                                      //プレイヤー基本情報初期化
{
	player_x     = 0;
	player_y     = 400;
	player_maxhp = 5;
    player_hp = 5;
	player_img   = LoadGraph("res/player.png");
	player_nodamagecnt = 0;                                         

}
void Player::Update()
{
    // 無敵カウンタ減少
    if(player_nodamagecnt > 0)
    {
        player_nodamagecnt--;
    }

    if(gPad._key & PAD_INPUT_LEFT)                                       //左ボタンで左移動,左に移動した場合は向きを左に設定
    {
        player_x-=4;
        player_arrow = -1;
    }
    if(gPad._key & PAD_INPUT_RIGHT)								         //右ボタンで右移動,右に移動した場合は向きを右に設定
    {
        player_x+=4;
        player_arrow = 1;
    }
    if(!isDashing && (gPad._trg & PAD_INPUT_5))                          // ダッシュ時間
    {
        isDashing = true;
        dashCount = 15;
    }
    if(isDashing)                                                        //ダッシュ速度
    {
        player_x += player_arrow * dashSpeed;
        dashCount--;
        if(dashCount <= 0)
        {
            isDashing = false;
        }
    }
   
     if(gPad._key & PAD_INPUT_1)                                         //上ボタンでジャンプ
    {
        if(!isJumping && player_y >= ground_y)                           // ジャンプ中でなく、地面にいる場合
        {
            isJumping = true;                                            // ジャンプ状態にする
            player_gravity = -25;                                        // 上方向の初期速度を設定
        }
	 }

     if(isJumping)
     {
         player_y += player_gravity;
		 player_gravity += 1;                                            // 重力を適用して下に落ちる
	    if(player_y >= ground_y)
        {
            player_y = ground_y;
            player_gravity = 0;
            isJumping = false;
        }	                                                              // ジャンプの重力を適用

     }

     if(player_hp <= 0)                                                   //hpがゼロ以下にならない（デス）
     {
         player_hp = 0;
     }
    
   
}

void Player::Draw()
{
        // 無敵時間中は点滅
    if (player_nodamagecnt > 0 && (player_nodamagecnt / 24) % 2 == 0) 
    {
        // 描画しない（returnで抜ける）
        return;
    }

    // 通常描画
    DrawGraph(player_x, player_y, player_img, TRUE);
    DrawFormatString(player_x, player_y - 32, GetColor(255, 0, 0), "HP: %d / %d", player_hp, player_maxhp);
    //// 当たり判定の描画（デバッグ用）
    //DrawBox(player_x + player_hitx, player_y + player_hity, 
    //        player_x + player_hitx + player_hitw, 
    //        player_y + player_hity + player_hith, 
    //    GetColor(0, 255, 0), TRUE);
}
