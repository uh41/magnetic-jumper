/*********************************************************************/
//* \file   scenebase.h
// * \brief  SceneBaseの基底クラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#pragma once

class SceneBase
{
public:
	SceneBase(); //コンストラクト
	virtual ~SceneBase(); //デストラクト

	virtual void Input(); //入力処理
	virtual void Process(); //更新処理
	virtual void Draw(); //描画処理

protected:

};

