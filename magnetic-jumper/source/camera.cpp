#include "camera.h"
#include "mymath.h"
#include "winmain.h"

Camera::Camera()
{
	_pos = VGet(SCREEN_W / 2, SCREEN_H / 2, 0);			//カメラ位置
	_lookat = VGet(SCREEN_W / 2, SCREEN_H / 2, 0);		//カメラの注視点
	_cameControl = 0;									//カメラ操作しない
	_scale = 1.0f;										//カメラの拡大率
	_rotate = 0.0f;										//カメラの回転角度
}

Camera::~Camera()
{
	//何もしない
}

void Camera::Pricess()
{
	//位置がリミットを超えないように(回転は加味せず)
	float left, top, right, bottom;								// リミットの座標
	left   = _rcLimit.x + _lookat.x / _scale;					// 左端
	right  = (_rcLimit.x + _rcLimit.w) - _lookat.x / _scale;	// 右端
	top    = _rcLimit.y + _lookat.y / _scale;					// 上端
	bottom = (_rcLimit.y + _rcLimit.h) - _lookat.y / _scale;	// 下端
	_pos.x = Clamp(left, right, _pos.x);						// X座標をリミットに合わせる
	_pos.y = Clamp(top, bottom, _pos.y);						// Y座標をリミットに合わせる

	//ビュー行列の生成
	MATRIX m = MGetTranslate(VScale(_pos, -1));					//カメラ位置を反転させて平行移動行列を生成
	m = MMult(m, MGetScale(VGet(_scale, _scale, 1)));			//拡大率を掛ける
	m = MMult(m, MGetRotZ(DegToRad(_rotate)));					//回転角度を掛ける
	m = MMult(m, MGetTranslate(_lookat));						//注視点を平行移動
	_mView = m;													//ビュー行列を設定
}
