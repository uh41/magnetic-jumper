/*********************************************************************/
// * \file   scenegamemain.cpp
// * \brief  ゲームメインクラス
// *ここに当たり判定を記述すること
// *
// * \author 鈴木裕稀
// * \date   2025/7/30
 /*********************************************************************/

#include "DxLib.h"
#include "gamepad.h"
#include "gamemain.h"
#include "mymath.h"
#include "mydraw.h"
#include "scenegamestageclear.h"
#include "scenegamemenu.h"
#include "scenegamemain.h"
#include "scenegameover.h"
#include "scenegameclear.h"

// コンストラクタ
SceneGameMain::SceneGameMain(int stageNo) : _stageNo(stageNo)
{
	_gNewScene = NULL; // 次のシーンを初期化

	_cgBg = LoadGraph("res/bg.png"); // 背景画像の読み込み

	_SHandle = LoadSoundMem("res/game_bgm.mp3"); // BGMの読み込み
	PlaySoundMem(_SHandle, DX_PLAYTYPE_LOOP);	 // ゲームBGMの再生

	bgSize_w = 1280; // 背景の幅
	bgSize_h = 720; // 背景の高さ

	//マップデータの初期化
	const auto path = _T("res\\04_platformerB\\");		// マップデータのパス
	const auto json = _T("mjtest.json");				// マップデータのJSONファイル名

	tiled::TiledMap* tiledMap = tiled::CreateMapData(path, json);	// TiledMapのポインタを取得
	_mapData = new MapData();										// マップデータのインスタンスを生成
	_mapData->SetMap(tiledMap);										// マップデータをセット
	// マップデータの読み込み
	if(!_mapData->Load(path))
	{
		//ロード失敗
		delete _mapData;	// マップデータのインスタンスを削除
	}

	//カメラのリミット設定
	_camera._rcLimit.x = 0;								// カメラのx座標 
	_camera._rcLimit.y = 0;								// カメラのy座標
	_camera._rcLimit.w = _mapData->GetWorldSizeW();		// カメラの幅
	_camera._rcLimit.h = _mapData->GetWorldSizeH();		// カメラの高さ

	player = new Player(); // プレイヤーの初期化
	player->Init(); // プレイヤーの初期化

	enemy = new Enemy(); // 敵の初期化
	enemy->Init(); // 敵の初期化

	item = new Item(); // アイテムの初期化
	item->Init(); // アイテムの初期化

	//ゲーム情報の初期化
	_gGameCnt = 0; // ゲームのカウントを初期化
}

// デストラクタ
SceneGameMain::~SceneGameMain()
{
	// ここで必要なリソースの解放を行う
	StopSoundMem(_SHandle);		// BGMの停止
	DeleteSoundMem(_SHandle);	// BGMの解放

	delete player;		// プレイヤーのインスタンスを削除
	delete enemy;		// 敵のインスタンスを削除
	delete item;		// アイテムのインスタンスを削除
	delete _mapData;	// マップデータのインスタンスを削除
}

// 入力処理
void SceneGameMain::Input()
{
	//何もしない
}

// 更新処理
void SceneGameMain::Process()
{
	_gGameCnt++; // ゲームのカウントを増加
	if(gPad._trg & PAD_INPUT_2) // ゲームパッドの2番ボタンが押されたら
	{
		SceneBase* scene = new SceneGameStageClear(1); // シナリオシーンを生成
		ChangeScene(scene); // シーンを変更
	}
	if(gPad._trg & PAD_INPUT_3) // ゲームパッドの3番ボタンが押されたら
	{
		SceneBase* scene = new SceneGameOver(); // シナリオシーンを生成
		ChangeScene(scene); // シーンを変更
	}
	if(gPad._trg & PAD_INPUT_4) // ゲームパッドの4番ボタンが押されたら
	{
		SceneBase* scene = new SceneGameMenu(); // シナリオシーンを生成
		ChangeScene(scene); // シーンを変更
	}

	player->Update();	// プレイヤーの更新処理
	enemy->Update();	// 敵の更新処理
	item->Update();		// アイテムの更新処理
	_camera.Pricess();	// カメラの更新処理

	// 当たり判定
	int px1 = player->GetHitBoxLeft();
	int py1 = player->GetHitBoxTop();
	int px2 = player->GetHitBoxRight();
	int py2 = player->GetHitBoxBottom();

	int ex1 = enemy->GetHitBoxLeft();
	int ey1 = enemy->GetHitBoxTop();
	int ex2 = enemy->GetHitBoxRight();
	int ey2 = enemy->GetHitBoxBottom();



	int ix1 = item->GetHitBoxLeft();
	int iy1 = item->GetHitBoxTop();
	int ix2 = item->GetHitBoxRight();
	int iy2 = item->GetHitBoxBottom();


	// 矩形同士の当たり判定
	if(px1 < ex2 && px2 > ex1 && py1 < ey2 && py2 > ey1)
	{
		player->Damage(1); // 無敵中は自動でHP減らない
	}

	if(px1 < ix2 && px2 > ix1 && py1 < iy2 && py2 > iy1)
	{
		if(item->Item_type == Item_heal)
		{
			if(player->player_hp < player->player_maxhp)
			{
				player->player_hp += 1;

			}
		}
	}

	//else if(core->HP <= 0) //gameover時
	//{

	//	gGameCnt = 0;  // シナリオカウンタのリセット

	//	SceneBase* scene = new SceneGameOver(); // シーンをゲームメインに切り替え
	//	ChangeScene(scene); // シーンを変更
	//}
	//else if(core->HP >= 5)
	//{
	//	//HPが5以上の時、ステージクリアかつゲームクリア
	//	SceneBase* scene = new SceneStageClear(); // シーンをゲームメインに切り替え
	//	ChangeScene(scene); // シーンを変更
	//}
}

// 描画処理
void SceneGameMain::Draw()
{
	DrawGraph(0, 0, _cgBg, FALSE); // 背景画像を描画

	MATRIX mView = _camera.GetViewMatrix(); // カメラのビュー行列を取得

	player->Draw();		// プレイヤーの描画
	enemy->Draw();		// 敵の描画
	item->Draw();		// アイテムの描画
	enemy->Update();	// 敵の描画

	//背景
	{
		//画像の中心位置が基底位置になるので、(0,0)が画像の左上になるように、ワールド座標を計算
		VECTOR world = VGet(static_cast<float>(bgSize_w) / 2.0f, static_cast<float>(bgSize_h) / 2.0f, 0.0f);	// ワールド座標の中心位置を計算
		MyDrawModiGraph(mView, world, 1.0f, 0.0f, bgSize_w, bgSize_h, _cgBg);									// ワールド座標に合わせて背景画像を描画
	}

	//_mapData->Draw(99999,-99999,mView); // マップデータの描画

	if(_mapData)
	{
		_mapData->Draw(mView); // マップデータの描画
	}
}
