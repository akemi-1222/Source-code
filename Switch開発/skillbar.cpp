//skillbar.cpp
//開発履歴
//2026.06.15  ファイルの作成 / 描画 / スペシャル発動中に満タン
//2026.06.16  スキルバーの調整

//==== インクルード ====
#include "skillbar.h"
#include "sprite.h"
#include "texture.h"
#include "score.h"
#include "player.h"

//==== グローバル変数 ====
Float3 g_posBar;           //中心座標
Float2 g_sizeBar;          //横縦サイズ
Float2 g_posTexCoordBar;   //テクスチャ座標（左上）0.0～1.0
Float2 g_sizeTexCoordBar;  //テクスチャサイズ（右上）0.0～1.0
Float4 g_colorBar;         //頂点カラー
unsigned int g_TextureBar; //テクスチャ番号

void InitBar()
{
	g_posBar = MakeFloat3(750.0f, 500.0f, 0.0f);          //(x, y, z)
	g_sizeBar = MakeFloat2(300.0f, 300.0f);           //(w, h)
	g_posTexCoordBar = MakeFloat2(0.0f, 0.0f);        //(u, v)
	g_sizeTexCoordBar = MakeFloat2(1.0f, 1.0f);       //(tw, th)
	g_colorBar = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);  //(r, g, b, a) 

	//テクスチャの読み込み
	g_TextureBar = LoadTexture("rom:/skillbar.tga");
}

void UninitBar()
{
	//テクスチャの開放
	UnloadTexture(g_TextureBar);
}

void DrawBar()
{
	//現在のゲージ量
	int gauge;

	if (IsSpecialActive())
		gauge = 7;  //常に満タンにする
	else
		gauge = GetSkillGauge();
	int frame = 7 - gauge;

	//横8分割
	float frameW = 1.0f / 8.0f;

	float u = frameW * frame;

	//四角形の描画
	DrawSpriteQuad(g_posBar.x, g_posBar.y, g_sizeBar.x, g_sizeBar.y,
		 g_colorBar.x, g_colorBar.y, g_colorBar.z, g_colorBar.w, g_TextureBar, u, g_posTexCoordBar.y, frameW, g_sizeTexCoordBar.y, 0.0f);
	
}
