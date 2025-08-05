#pragma once


class Enemy
{
public:
		Enemy();
	virtual ~Enemy();
	virtual void Update();    // 更新
	virtual void Init();      //初期化
	virtual void Draw();      // 描画
public:
	int enemy_x;              // 敵のX座標
	int enemy_y;              // 敵のY座標
	int enemy_w;              // 敵の幅
	int enemy_h;              // 敵の高さ
	int enemy_hp;             // 敵のHP
	int enemy_maxhp;          // 敵の最大HP
	int motId;                // モーションID
	int motcnt;               // モーションカウンタ
	int animcnt;              // アニメーションカウンタ
	int speed;                // 移動速度
	int enemy_img;            //敵画像					      
	
	//-----------------------------------------------もしかしたらいらないかも
	int enemy_arrow;          //敵の向き（0:左、1:右）
	int enemy_cnt;            //敵のカウント

	int enemy_hitx= -8;       //敵の当たり判定の座標と大きさ       
	int enemy_hity=-16;       //
	int enemy_hitw= 32;       //
	int enemy_hith= 16;       //
    //--------------------------------------------------
	int enemy_x1;            // 敵の当たり判定の左上座標
	int enemy_y1;
	int enemy_x2;            // 敵の当たり判定の右下座標
	int enemy_y2;


	int GetHitBoxLeft()   const { return enemy_x + enemy_hitx; }
	int GetHitBoxRight()  const { return enemy_x + enemy_hitx + enemy_hitw; }
	int GetHitBoxTop()    const { return enemy_y + enemy_hity; }
	int GetHitBoxBottom() const { return enemy_y + enemy_hity + enemy_hith; }
};
