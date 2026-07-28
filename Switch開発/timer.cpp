//timer.cpp
//開発履歴
//2026.06.17  ファイルの作成 / 針の動き

//==== インクルード ====
#include <iostream>
#include "timer.h"
#include "main.h"
#include "sprite.h"
#include "texture.h"

//==== グローバル変数 ====
Float3 g_posTime;           //中心座標
Float2 g_sizeTime;          //横縦サイズ
Float2 g_posTexCoordTime;   //テクスチャ座標（左上）0.0～1.0
Float2 g_sizeTexCoordTime;  //テクスチャサイズ（右上）0.0～1.0
Float4 g_colorTime;         //頂点カラー
float  g_angleTime;         //回転角度（0°～ 360°）
unsigned int g_TextureTime; //テクスチャ番号

int g_Time;     // 残り時間
bool g_TimeUp;  // 時間切れ

void InitTimer()
{
    g_posTime = MakeFloat3(710.0f, -345.0f, 0.0f);     //(x, y, z)
    g_sizeTime = MakeFloat2(175.0f, 175.0f);           //(w, h)
    g_posTexCoordTime = MakeFloat2(0.0f, 0.0f);        //(u, v)
    g_sizeTexCoordTime = MakeFloat2(1.0f, 1.0f);       //(tw, th)
    g_colorTime = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);  //(r, g, b, a) 
    g_angleTime = 0.0f;
    //テクスチャの読み込み
    g_TextureTime = LoadTexture("rom:/time.tga");

    g_Time = 30 * 60;   //60秒
    g_TimeUp = false;
}

void UninitTimer()
{
    UnloadTexture(g_TextureTime);
}

void UpdateTimer()
{
    //デバッグ用
    std::cout << "SCORE : " << g_Time / 60 << std::endl;

   if (g_Time > 0)
   {
        g_Time--;
   }
   else
   {
       StartSceneChange(E_SCENE_RESULT);
   }

   //残り時間の場合
   float rate = (float)g_Time / (30.0f * 60.0f);

   //360ど回転
   g_angleTime = 360.0f * (1.0f - rate);
}

void DrawTimer()
{

    //四角形の描画
    DrawSpriteQuad(g_posTime.x, g_posTime.y, g_sizeTime.x, g_sizeTime.y,
         g_colorTime.x, g_colorTime.y, g_colorTime.z, g_colorTime.w, g_TextureTime, g_posTexCoordTime.x, g_posTexCoordTime.y, g_sizeTexCoordTime.x, g_sizeTexCoordTime.y, g_angleTime);
}

