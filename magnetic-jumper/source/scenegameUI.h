/*********************************************************************/
//* \file   scenegameUI.h
// * \brief  UIクラス
// *
// * \author 鈴木裕稀
// * \date   2025/7/22
 /*********************************************************************/

#pragma once
#include "scenebase.h"

class SceneGameUI : public SceneBase
{
public:
	SceneGameUI();						// コンストラクタ
	virtual ~SceneGameUI();				// デストラクタ

	virtual void Input() override;		// 入力処理
	virtual void Process() override;	// 更新処理
	virtual void Draw() override;		// 描画処理

	
protected:

};

