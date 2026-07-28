//開発履歴
//2026.05.15  テクスチャ貼り付けの実装
//2026.05.22  objectファイルの作成
//2026.05.29  controllerファイルの追加
//2026.06.05  starファイルの追加
//2026.06.12  scoreファイルの追加
//2026.06.17  画面遷移
//2026.06.18  ボタンの追加

// ============================= //
//		　インクルード			 //
// ============================= //
#include "main.h"
#include "controller.h"
#include "texture.h"
#include "sprite.h"
#include "object.h"
#include "startscreen.h"
#include "bg.h"
#include "player.h"
#include "star.h"
#include "score.h"
#include "skillbar.h"
#include "timer.h"
#include "result.h"
#include "button.h"

// ============================= //
//		プロトタイプ宣言		 //
// ============================= //
void Init();    //初期化処理
void Uninit();  //終了処理
void Update();  //更新処理
void Draw();    //描画処理

// ============================= //
//		グローバル変数宣言		 //
// ============================= //
E_SCENE_TYPE g_scene = E_SCENE_TITLE;

// ============================= //
//	  　エントリーポイント		 //
// ============================= //
extern "C" void nnMain()
{
	//初期化処理
	Init();

    while( true )
	{
		//更新処理
		Update();

		// 描画処理	
		Draw();
	}
	//終了処理
	Uninit();
}

// ============================= //
//		　　初期化処理　		 //
// ============================= //
void Init()
{
	InitSystem();      //システムの初期化
	InitController();  //コントローラーの初期化
	InitSprite();      //スプライトの初期化
	InitStart();       //スタート画面の初期化
	InitBg();          //バックグラウンドの初期化
	InitStar();        //星の初期化
	InitPlayer();      //プレイヤーの初期化
	InitScore();       //スコアの初期化
	InitBar();         //スキルバーの初期化
	InitTimer();       //タイマーの初期化
	InitResult();      //結果画面の初期化
	InitButton();      //ボタンの初期化
	
	//InitObject();      //オブジェクトの初期化
}

// ============================= //
//		　　終了処理　　		 //
// ============================= //
void Uninit()
{
	//UninitObject();      //オブジェクトの終了
	UninitButton();      //ボタンの終了
	UninitResult();      //結果画面の終了
	UninitTimer();       //タイマーの終了
	UninitBar();         //スキルバーの終了
	UninitPlayer();      //プレイヤーの終了
	UninitStar();        //星の終了
	UninitBg();          //バックグラウンドの終了
	UninitStart();       //スタート画面の終了
	UninitSprite();      //スプライトの終了
	UninitController();  //コントローラーの終了
	UninitSystem();      //システムの終了
}

// ============================= //
//		　　更新処理　　		 //
// ============================= //
void Update()
{
	switch (g_scene)
	{
	case E_SCENE_TITLE:
		UpdateController();  //コントローラーの更新
		UpdateStart();       //スタート画面の更新
		UpdateButton();      //ボタンの更新
		break;
	case E_SCENE_GAME:
		UpdateController();  //コントローラーの更新
		UpdateStar();        //星の更新
		UpdatePlayer();      //プレイヤーの更新
		UpdateTimer();       //タイマーの更新
		break;
	case E_SCENE_RESULT:
		UpdateController();  //コントローラーの更新
		UpdateResult();      //結果画面の更新
		break;
	}
}

// ============================= //
//		　　描画処理　　		 //
// ============================= //
void Draw()
{
	//背景色で画面をクリア
	glClearColor(0.0f, 0.0f, 0.5f, 1.0f);
	//R,G,B,A(それぞれ0.0～1.0の間)
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	switch (g_scene)
	{
	case E_SCENE_TITLE:
		DrawStart();    //スタート画面の描画
		DrawButton();   //ボタンの描画
		break;
	case E_SCENE_GAME:
		DrawBg();       //バックグラウンドの描画
		DrawTimer();    //タイマーの描画
		DrawStar();     //星の描画
		DrawPlayer();   //プレイヤーの描画
		DrawScore();    //スコアの描画
		DrawBar();      //スキルバーの描画
		break;
	case E_SCENE_RESULT:
		DrawResult();   //結果画面の描画
		DrawScoreResult();   //スコアの描画
		InitButton();   //ボタンの初期化
		InitStar();     //星の初期化
		InitScore();    //スコアの初期化
		InitBar();      //スキルバーの初期化
		InitPlayer();   //プレイヤーの初期化
		InitTimer();    //タイマーの初期化
		InitStart();    //スタート画面の初期化
		break;
	}

	glFinish();

	//画面の切り替え
	SwapBuffers();
}

void StartSceneChange(E_SCENE_TYPE next)
{
	g_scene = next;
}