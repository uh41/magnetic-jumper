#pragma once
#include "DxLib.h"
#include "mymath.h"

class Camera
{
public:
	Camera();		//コンストラクタ
	~Camera();		//デストラクタ

	void Pricess();								//カメラの更新処理
	MATRIX GetViewMatrix() { return _mView; }	//ビュー行列を取得

	int _cameControl;	//カメラ操作するなら1
	MATRIX _mView;		//ビュー行列
	VECTOR _pos;		//カメラ位置
	VECTOR _lookat;		//カメラの注視点。画面のここを中心に、拡大/回転する
	float _scale;		//カメラの拡大率
	float _rotate; 		//カメラの回転角度(degree)

	MYRECT _rcLimit;	//world座標でリミット設定
};

