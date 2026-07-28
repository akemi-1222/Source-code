//result.cpp
//開発履歴
//2026.06.17  ファイルの作成 / 表示 /ボタン・タッチスクリーンの実装

//==== インクルード ====
#include <iostream>
#include "result.h"
#include "sprite.h"
#include "texture.h"
#include "controller.h"

//==== グローバル変数 ====
Float3 g_posResult;           //中心座標
Float2 g_sizeResult;          //横縦サイズ
Float2 g_posTexCoordResult;   //テクスチャ座標（左上）0.0～1.0
Float2 g_sizeTexCoordResult;  //テクスチャサイズ（右上）0.0～1.0
Float4 g_colorResult;         //頂点カラー
float  g_angleResult;         //回転角度（0°～ 360°）
unsigned int g_TextureResult; //テクスチャ

//==== 初期化 ====
void InitResult()
{
	//ポリゴンのパラメータの初期化
	//パラメータは各自で好きに編集
	g_posResult = MakeFloat3(0.0f, 0.0f, 0.0f);              //(x, y, z)
	g_sizeResult = MakeFloat2(SCREEN_WIDTH, SCREEN_HEIGHT);  //(w, h)
	g_posTexCoordResult = MakeFloat2(0.0f, 0.0f);            //(u, v)
	g_sizeTexCoordResult = MakeFloat2(-1.0f, 1.0f);           //(tw, th)
	g_colorResult = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);      //(r, g, b, a) 
	g_angleResult = 180.0f;

	//テクスチャの読み込み
	g_TextureResult = LoadTexture("rom:/result.tga");
}

//===== 終了処理 ====
void UninitResult()
{
	//テクスチャの開放
	UnloadTexture(g_TextureResult);
}

//==== 更新処理 ====
void UpdateResult()
{
	//==== ボタン入力 ====
	if (GetControllerPress(NpadButton::B::Index))
	{
		StartSceneChange(E_SCENE_GAME);
	}
	if (GetControllerPress(NpadButton::X::Index))
	{
		StartSceneChange(E_SCENE_TITLE);
	}

	//==== タッチスクリーン ====
	if (GetControllerTouchScreen())
	{
		//デバッグ用
		//std::cout << "X: " << GetControllerTouchScreenPosition().x << "Y: " << GetControllerTouchScreenPosition().y << std::endl;

		if (GetControllerTouchScreenPosition().x < 350 && GetControllerTouchScreenPosition().x > -350)
		{
			if (GetControllerTouchScreenPosition().y < 310 && GetControllerTouchScreenPosition().y > 210)
				StartSceneChange(E_SCENE_GAME);
			if (GetControllerTouchScreenPosition().y < 510 && GetControllerTouchScreenPosition().y > 360)
				StartSceneChange(E_SCENE_TITLE);
		}		
	}
}

//==== 描画処理 ====
void DrawResult()
{
	//四角形の描画
	DrawSpriteQuad(g_posResult.x, g_posResult.y, g_sizeResult.x, g_sizeResult.y, g_colorResult.x, g_colorResult.y, g_colorResult.z, g_colorResult.w,
		g_TextureResult, g_posTexCoordResult.x, g_posTexCoordResult.y, g_sizeTexCoordResult.x, g_sizeTexCoordResult.y, g_angleResult);
}
