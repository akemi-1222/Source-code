//startscreen.cpp
//開発履歴
//2026.06.17  ファイルの作成 / 表示 /ボタン・タッチスクリーンの実装

//==== インクルード ====
#include <iostream>
#include "startscreen.h"
#include "sprite.h"
#include "texture.h"

//==== グローバル変数 ====
Float3 g_posStart;           //中心座標
Float2 g_sizeStart;          //横縦サイズ
Float2 g_posTexCoordStart;   //テクスチャ座標（左上）0.0～1.0
Float2 g_sizeTexCoordStart;  //テクスチャサイズ（右上）0.0～1.0
Float4 g_colorStart;         //頂点カラー
float  g_angleStart;         //回転角度（0°～ 360°）
unsigned int g_TextureStart; //テクスチャ

//==== 初期化 ====
void InitStart()
{
	//ポリゴンのパラメータの初期化
	//パラメータは各自で好きに編集
	g_posStart = MakeFloat3(0.0f, 0.0f, 0.0f);              //(x, y, z)
	g_sizeStart = MakeFloat2(SCREEN_WIDTH, SCREEN_HEIGHT);  //(w, h)
	g_posTexCoordStart = MakeFloat2(0.0f, 0.0f);            //(u, v)
	g_sizeTexCoordStart = MakeFloat2(-1.0f, 1.0f);           //(tw, th)
	g_colorStart = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);      //(r, g, b, a) 
	g_angleStart = 180.0f;

	//テクスチャの読み込み
	g_TextureStart = LoadTexture("rom:/startscreen.tga");
}

//===== 終了処理 ====
void UninitStart()
{
	//テクスチャの開放
	UnloadTexture(g_TextureStart);
}

//==== 更新処理 ====
void UpdateStart()
{
}

//==== 描画処理 ====
void DrawStart()
{
	//四角形の描画
	DrawSpriteQuad(g_posStart.x, g_posStart.y, g_sizeStart.x, g_sizeStart.y, g_colorStart.x, g_colorStart.y, g_colorStart.z, g_colorStart.w,
		g_TextureStart, g_posTexCoordStart.x, g_posTexCoordStart.y, g_sizeTexCoordStart.x, g_sizeTexCoordStart.y, g_angleStart);
}
