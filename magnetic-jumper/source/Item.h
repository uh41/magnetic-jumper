#pragma once
#include"Dxlib.h"


class Item 
{
public:
	Item();
	virtual~Item();
	virtual void Update();           // 更新
	virtual void Init();             // 初期化
	virtual void Draw();             // 描画

	int Item_type;             // アイテムの種類（例：1:ライフアップ、2:スコアアップなど）
	

protected:
	
	int item_x;                // アイテムのX座標
	int item_y;                // アイテムのY座標
	int item_w;                // アイテムの幅
	int item_h;                // アイテムの高さ
    int item_img;              // アイテム画像

	//----------------------------------------- 当たり判定関連
	int item_hitx = 0;
	int item_hity = 0;
	int item_hitw = 32;
	int item_hith = 32;
    
public:
	int GetHitBoxLeft()   const { return item_x + item_hitx; }
	int GetHitBoxRight()  const { return item_x + item_hitx + item_hitw; }
	int GetHitBoxTop()    const { return item_y + item_hity; }
	int GetHitBoxBottom() const { return item_y + item_hity + item_hith; }

	


};

constexpr int Item_heal   = 0;
constexpr int Item_energy = 1;

//extern Item gItem; // アイテムのグローバル変数