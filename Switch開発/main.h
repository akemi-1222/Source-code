#pragma once

#include "system.h"

// ============================= //
//		　マクロ宣言			 //
// ============================= //
#define SCREEN_WIDTH		(1920)
#define SCREEN_HEIGHT		(1080)

#define SCREEN_CENTER_X		(SCREEN_WIDTH/2)
#define SCREEN_CENTER_Y		(SCREEN_HEIGHT/2)

#define NUM_VERTEX_QUADS		(4)	// 頂点数(四角形)


enum OBJ_DIR
{
	OBJ_DIR_L = 0,	// 左
	OBJ_DIR_U,		// 上
	OBJ_DIR_R,		// 右
	OBJ_DIR_D,		// 下

	OBJ_DIR_MAX,		// 終端
};

enum E_SCENE_TYPE{
	E_SCENE_TITLE = 0,	// タイトル
	E_SCENE_GAME,		// ゲームメイン
	E_SCENE_RESULT,		// エンディング

	E_SCENE_MAX,	// 終端
};

// ============================= //
//		　構造体宣言			 //
// ============================= //
// 頂点情報
struct VERTEX_3D
{
	Float3 Position;	// 座標
	Float4 Color;		// 色
	Float2 TexCoord;	// テクスチャ座標
};

// オブジェクト
struct TObject
{
	Float3	mPos;		// 座標設定(x,y)
	Float2	mSize;		// サイズ設定(w,h)
	Float4	mColor;		// 色設定(r,g,b,a)
	Float2	mPosTex;	// テクスチャ座標(u,v)
	Float2	mSizeTex;	// テクスチャサイズ(tw,th)
	float	mAngle;		// 角度

	Float3	mVel;		// 移動方向(x,y)
	OBJ_DIR	mDir;		// 向き
	int		mUse;		// 使用の有無
};

// ============================= //
//		　プロトタイプ宣言		 //
// ============================= //
E_SCENE_TYPE GetCurrentScene();				// 現在シーン取得関数
E_SCENE_TYPE GetNextScene();				// 次回シーン取得関数
void StartSceneChange(E_SCENE_TYPE next);	// シーン遷移関数


