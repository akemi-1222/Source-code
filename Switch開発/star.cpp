//star.cpp
//開発履歴
//2026.06.05  ファイルの作成 / アニメーションの実装 / x軸ランダム配置
//2026.06.10  複数表示 
//2026.06.11  落下処理 / 画面内に表示
//2026.06.12  プレイヤーとの当たり判定 / スコアの取得

//==== インクルード ====
#include <math.h>
#include "star.h"
#include "sprite.h"
#include "texture.h"
#include "player.h"
#include "score.h"

//==== 定数 ====
#define MAX_STAR 10

//==== 構造体 ====
struct STAR {
	Float3 pos;  //座標
	int frame;   //現在フレーム
	int timer;   //アニメーションタイマー
	int respawnTimer;  
	int respawnTime;
	float speed;  //速さ
	bool active; //使用中フラグ
};

STAR g_Star[MAX_STAR];

//==== グローバル変数 ====
Float2 g_sizeStar;          //横縦サイズ
Float4 g_colorStar;         //頂点カラー
float g_colorTimer;         //色の変化
float  g_angleStar;         //回転角度（0°～ 360°）
unsigned int g_TextureStar; //テクスチャ番号
const int g_MaxFrameStar = 13;  //総フレーム数
const int g_FrameSpeedStar = 5; //速度
int g_SideFlag = 0;              //偶数奇数判定（左右

//==== 初期化 ====
void InitStar()
{
	//ポリゴンのパラメータの初期化
	g_sizeStar = MakeFloat2(200.0f, 200.0f);           //(w, h)
	g_colorStar = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);  //(r, g, b, a) 
	g_angleStar = 0.0f;   //角度
	//テクスチャの読み込み
	g_TextureStar = LoadTexture("rom:/Star.tga");

	for (int i = 0; i < MAX_STAR; i++)
	{
		g_Star[i].active = true;

		//位置
        //x座標ランダム
        if (g_SideFlag % 2)
            g_Star[i].pos.x = (float)(rand() % SCREEN_WIDTH / 2) - g_sizeStar.x;
        else
            g_Star[i].pos.x = -(float)(rand() % SCREEN_WIDTH / 2) + g_sizeStar.x;
        g_SideFlag++;
        //g_Star[i].pos.x = GetRamdomStarX();
		g_Star[i].pos.y = -SCREEN_HEIGHT / 2;
		g_Star[i].pos.z = 0.0f;

		//アニメーション開始位置をランダム
		g_Star[i].frame = rand() % g_MaxFrameStar;
		g_Star[i].timer = rand() % g_FrameSpeedStar;

		g_Star[i].respawnTimer = 0;
		g_Star[i].respawnTime = 60 + rand() % 60;

		g_Star[i].speed = 2.2f + (float)(rand() % 6);
	}
}

//===== 終了処理 ====
void UninitStar()
{
	//テクスチャの開放
	UnloadTexture(g_TextureStar);
}

//==== 更新処理 ====
void UpdateStar()
{
    for (int i = 0; i < MAX_STAR; i++)
    {
        //ジャンボスター発動中か
        if (IsJumboStar())
        {
            g_sizeStar.x = 300.0f;
            g_sizeStar.y = 300.0f;

            // RGBをずらして虹色にする
            g_colorTimer += 0.08f;
            g_colorStar.x = 0.8f + sinf(g_colorTimer) * 0.2f;
            g_colorStar.y = 0.8f + sinf(g_colorTimer + 2.0f) * 0.2f;
            g_colorStar.z = 0.8f + sinf(g_colorTimer + 4.0f) * 0.2f;

            g_Star[i].speed += 0.5f;
        }
        else
        {
            g_sizeStar.x = 200.0f;
            g_sizeStar.y = 200.0f;

            g_colorStar.x = 1.0f;
            g_colorStar.y = 1.0f;
            g_colorStar.z = 1.0f;

        }

        //星が有効なとき
        if (g_Star[i].active)
        {
            //アニメーション更新
            g_Star[i].timer++;

            if (g_Star[i].timer >= g_FrameSpeedStar)
            {

                g_Star[i].timer = 0;

                g_Star[i].frame++;

                if (g_Star[i].frame >= g_MaxFrameStar)
                {
                    g_Star[i].frame = 0;
                }
            }

            //落下
            g_Star[i].pos.y += g_Star[i].speed;

            //プレイヤーとの当たり判定
            if (CheckCollisionPlayer(i))
            {
                // 星を取得
                EraseStar(i);

                //スコアカウント
                //ジャンボスター発動中か
                if (IsJumboStar())
                {
                    AddScore(2);
                }
                else
                {
                    AddScore(1);
                }

                //ゲージカウント
                AddSkillGauge();

            }
        
            //画面外へ出たら非表示
            if (g_Star[i].pos.y > SCREEN_HEIGHT + 100)
            {
                EraseStar(i);
            }

        }
        //星が無効なとき
        else
        {

            g_Star[i].respawnTimer++;

            if (g_Star[i].respawnTimer >= g_Star[i].respawnTime)
            {

                //上から再出現
                //ランダム位置へ再配置
                if (g_SideFlag % 2)
                    g_Star[i].pos.x = (float)(rand() % SCREEN_WIDTH / 2) - g_sizeStar.x;
                else
                    g_Star[i].pos.x = -(float)(rand() % SCREEN_WIDTH / 2) + g_sizeStar.x;

                g_SideFlag++;

                g_Star[i].pos.y = -SCREEN_HEIGHT / 2;
                g_Star[i].pos.z = 0.0f;

                // アニメーション初期化
                g_Star[i].frame = 0;
                g_Star[i].timer = 0;

                // 落下速度をランダム
                g_Star[i].speed = 2.2f + (rand() % 6);
                g_Star[i].active = true;

            }
        }

    }
}

//==== 描画処理 ====
void DrawStar()
{
	//スプライトシート１コマ分の幅
	float frameW = 1.0f / g_MaxFrameStar;

	for (int i = 0; i < MAX_STAR; i++)
	{
		if (!g_Star[i].active)
			continue;

		float u = frameW * g_Star[i].frame;

		//四角形の描画
		DrawSpriteQuad(g_Star[i].pos.x, g_Star[i].pos.y, g_sizeStar.x, g_sizeStar.y,
			g_colorStar.x, g_colorStar.y, g_colorStar.z, g_colorStar.w, g_TextureStar, u, 0.0f, frameW, 1.0f, g_angleStar);

	}
}

void EraseStar(int starIndex)
{
    g_Star[starIndex].active = false;
    g_Star[starIndex].respawnTimer = 0;
    g_Star[starIndex].respawnTime = 30 + rand() % 60;  //次回出現までの時間をランダム
}

bool CheckCollisionPlayer(int starIndex)
{
    Float3 playerPos = GetPlayerPos();
    Float2 playerSize = GetPlayerSize();

    float dx = fabs(g_Star[starIndex].pos.x - playerPos.x);
    float dy = fabs(g_Star[starIndex].pos.y - playerPos.y);

    //本体
    if (dx < (g_sizeStar.x + playerSize.x) * 0.3f &&
        dy < (g_sizeStar.y + playerSize.y) * 0.3f)
    {
        return true;
    }
    //左分身
    if (IsCloneActive())
    {
        dx = fabs(g_Star[starIndex].pos.x - (playerPos.x - 350.0f));
        if (dx < (g_sizeStar.x + playerSize.x) * 0.3f &&
            dy < (g_sizeStar.y + playerSize.y) * 0.3f)
        {
            return true;
        }
    }
    //右分身
    if (IsCloneActive())
    {
        dx = fabs(g_Star[starIndex].pos.x - (playerPos.x + 350.0f));
        if (dx < (g_sizeStar.x + playerSize.x) * 0.3f &&
            dy < (g_sizeStar.y + playerSize.y) * 0.3f)
        {
            return true;
        }
    }

    return false;
}
