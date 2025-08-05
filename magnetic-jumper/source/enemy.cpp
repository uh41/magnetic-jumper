#include "Enemy.h"
#include "DxLib.h"

Enemy::Enemy()
	: enemy_x(700), enemy_y(400), enemy_w(0), enemy_h(0),enemy_cnt(120)
	
{
}

Enemy::~Enemy()
{

}

void Enemy::Init()
{
	
}

void Enemy::Update()
{
	enemy_cnt--;
	if(enemy_cnt <= 0)
	{
		enemy_arrow = 1 - enemy_arrow;                                // 2•bŒo‚Á‚½‚çŒü‚«‚ð•Ï‚¦‚é
		enemy_cnt = 120;                                              // ‚»‚µ‚ÄƒJƒEƒ“ƒg‚ðƒŠƒZƒbƒg
    }										                          
											                          
	if(enemy_arrow == 0) 					                          
	{										                          
		enemy_x -= 1;                                                 // ¶‚É•à‚­
	} 				                                                  
	else 			                                                  
	{				                                                  
		enemy_x += 1;                                                 // ‰E‚É•à‚­
	}

	DrawBox(enemy_x+enemy_hitx,                                       // “G‚Ì“–‚½‚è”»’è•`ŽÊ 
		enemy_y+enemy_hity,
		enemy_x + enemy_hitx + enemy_hitw,							  // “G‚Ì“–‚½‚è”»’è‚Ì‰E‰ºÀ•W
		enemy_y+ enemy_hity + enemy_hith, 
GetColor(255, 0, 0), TRUE); 

}

void Enemy::Draw()
{
	DrawString(enemy_x, enemy_y, "Enemy", GetColor(255, 0, 0));       //“G‚Ì‰æ‘œ•`ŽÊ
}