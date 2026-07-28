//bg.cpp

//==== インクルード ====
#include "bg.h"
#include "sprite.h"
#include "texture.h"

//==== グローバル変数 ====
Float3 g_posBg;           //中心座標
Float2 g_sizeBg;          //横縦サイズ
Float2 g_posTexCoordBg;   //テクスチャ座標（左上）0.0～1.0
Float2 g_sizeTexCoordBg;  //テクスチャサイズ（右上）0.0～1.0
Float4 g_colorBg;         //頂点カラー
float  g_angleBg;         //回転角度（0°～ 360°）
unsigned int g_TextureBg; //テクスチャ

//==== 初期化 ====
void InitBg()
{
	//ポリゴンのパラメータの初期化
	//パラメータは各自で好きに編集
	g_posBg = MakeFloat3(0.0f, 0.0f, 0.0f);              //(x, y, z)
	g_sizeBg = MakeFloat2(SCREEN_WIDTH, SCREEN_HEIGHT);  //(w, h)
	g_posTexCoordBg = MakeFloat2(0.0f, 0.0f);            //(u, v)
	g_sizeTexCoordBg = MakeFloat2(1.0f, 1.0f);           //(tw, th)
	g_colorBg = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);      //(r, g, b, a) 
	g_angleBg = 180.0f;

	//テクスチャの読み込み
	g_TextureBg = LoadTexture("rom:/bg.tga");
}

//===== 終了処理 ====
void UninitBg()
{
	//テクスチャの開放
	UnloadTexture(g_TextureBg);
}

//==== 更新処理 ====
void UpdateBg()
{

}

//==== 描画処理 ====
void DrawBg()
{
	//四角形の描画
	DrawSpriteQuad(g_posBg.x, g_posBg.y, g_sizeBg.x, g_sizeBg.y, g_colorBg.x, g_colorBg.y, g_colorBg.z, g_colorBg.w,
		g_TextureBg, g_posTexCoordBg.x, g_posTexCoordBg.y, g_sizeTexCoordBg.x, g_sizeTexCoordBg.y, g_angleBg);
}