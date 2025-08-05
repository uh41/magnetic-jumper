#include "Dxlib.h"
#include "Item.h"


Item::Item()
{
	Item_type = 0; // アイテムの種類を初期化
}
Item::~Item()
{
}

void Item::Init()
{

	item_img = LoadGraph("res/uiHeart.png"); // アイテム画像のロード
}

void Item::Update()
{
	switch(Item_type)
	{
		case Item_heal:
		{
			item_x=100;
			item_y=400;
		}
		break;
		
		case Item_energy:
		{
		}
		break;
		
		
		default:
			break;
	}

}

void Item::Draw()
{
	if(Item_type == Item_heal)
	{
		DrawGraph(item_x, item_y, item_img, TRUE);
	}
	

}