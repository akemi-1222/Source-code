//object.cpp
//開発履歴
//2026.05.22  ファイル分割してオブジェクト単位のソースにする

//==== インクルード ====
#include "object.h"
#include "sprite.h"
#include "texture.h"

//==== グローバル変数 ====
Float3 g_posObject;           //中心座標
Float2 g_sizeObject;          //横縦サイズ
Float2 g_posTexCoordObject;   //テクスチャ座標（左上）0.0～1.0
Float2 g_sizeTexCoordObject;  //テクスチャサイズ（右上）0.0～1.0
Float4 g_colorObject;         //頂点カラー
unsigned int g_Texture[5]; //テクスチャ番号
float move = 0.0f;
bool isIncreasing;

enum TextNum
{
	texture,
	ball,
	grass,
	sky,
	slime
};

//==== 初期化 ====
void InitObject()
{
	//ポリゴンのパラメータの初期化
	//パラメータは各自で好きに編集
	g_posObject = MakeFloat3(0.0f, 0.0f, 0.0f);          //(x, y, z)
	g_sizeObject = MakeFloat2(400.0f, 400.0f);           //(w, h)
	g_posTexCoordObject = MakeFloat2(0.0f, 0.0f);        //(u, v)
	g_sizeTexCoordObject = MakeFloat2(1.0f, 1.0f);       //(tw, th)
	g_colorObject = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);  //(r, g, b, a) 

	//テクスチャの読み込み
	g_Texture[texture] = LoadTexture("rom:/texture.tga");
	g_Texture[ball] = LoadTexture("rom:/ball.tga");
	g_Texture[grass] = LoadTexture("rom:/grass.tga");
	g_Texture[sky] = LoadTexture("rom:/sky.tga");
	g_Texture[slime] = LoadTexture("rom:/slime.tga");
}

//===== 終了処理 ====
void UninitObject()
{
	//テクスチャの開放
	for (int i = 0; i < 5; i++)
	{
		UnloadTexture(g_Texture[i]);
	}
}

//==== 更新処理 ====
void UpdateObject()
{
	if (isIncreasing)
	{
		move += 3.0f;

		if (move >= 300.0f)
		{
			move = 300.0f;
			isIncreasing = false;
		}
	}
	else
	{
		move -= 3.0f;

		if (move <= 0.0f)
		{
			move = 0.0f;
			isIncreasing = true;
		}
	}
}

//==== 描画処理 ====
void DrawObject()
{
	//四角形の描画
	//DrawSpriteQuad(g_posObject.x, g_posObject.y, g_sizeObject.x, g_sizeObject.y,
		 //g_colorObject.x, g_colorObject.y, g_colorObject.z, g_colorObject.w, g_Texture[sky], g_posTexCoordObject.x, g_posTexCoordObject.y, g_sizeTexCoordObject.x, g_sizeTexCoordObject.y);
	//DrawSpriteQuad(0.0f, 350.0f, 1000.0f, 200.0f, 1.0f, 1.0f, 1.0f, 1.0f, g_Texture[grass], 0.0f, 0.0f, 1.0f, 1.0f);
	//DrawSpriteQuad(250.0f, 300.0f - move, 150.0f, 150.0f, 1.0f, 0.3f, 0.3f, 1.0f, g_Texture[ball], 0.0f, 0.0f, 1.0f, 1.0f);
	//DrawSpriteQuad(550.0f, -250.0f, 250.0f, 250.0f, 1.0f, 1.0f, 1.0f, 1.0f, g_Texture[texture], 0.0f, 0.0f, 1.0f, 1.0f);
	//DrawSpriteQuad(-300.0f - move, 200.0f, 200.0f, 200.0f, 1.0f, 1.0f, 1.0f, 1.0f, g_Texture[slime], 0.0f, 0.0f, 1.0f, 1.0f);

}