//score.cpp
//開発履歴
//2026.06.12  ファイルの作成 / スコアの取得
//2026.06.16  スコアの描画途中
//2026.06.17　スコアの描画 / 配置・大きさ・向き

//==== インクルード ====
#include <iostream>
#include "score.h"
#include "sprite.h"
#include "texture.h"

//==== グローバル変数 ====
int g_Score;
int g_SaveScore = 0;

unsigned int g_TextureNumber;

void InitScore()
{
	g_Score = 0;

	g_TextureNumber = LoadTexture("rom:/number.tga");
}

void UninitScore()
{
	UnloadTexture(g_TextureNumber);
}

void DrawScore()
{
    //表示位置
    float startX = -850.0f;
    float startY = -450.0f;

    //1文字のサイズ
    float width = 250.0f;
    float height = 200.0f;

    //スコアを文字列へ変換
    char scoreText[16];
    sprintf(scoreText, "%d", g_Score);

    //桁数取得
    int length = strlen(scoreText);

    for (int i = 0; i < length; i++)
    {
        //文字 → 数字
        int number = scoreText[i] - '0';
        // 横10分割
        float frameW = 1.0f / 10.0f;
        //数字のUV座標
        float u = frameW * number;

        DrawSpriteQuad(startX + i * (width - 120.0f), startY, width, height, 1.0f, 1.0f, 1.0f, 1.0f,
            g_TextureNumber, u, 0.0f, frameW, -1.0f, 0.0f);
    }

    //デバッグ用
    std::cout << "SCORE : " << g_Score << std::endl;
}

void DrawScoreResult()
{
    if (g_Score > 0)
        SaveScore();

    //表示位置
    float start2X = -50.0f;
    float start2Y = 70.0f;

    //1文字のサイズ
    float width2 = 250.0f;
    float height2 = 200.0f;

    //スコアを文字列へ変換
    char scoreText2[16];
    sprintf(scoreText2, "%d", g_SaveScore);

    //桁数取得
    int length2 = strlen(scoreText2);

    for (int i = 0; i < length2; i++)
    {
        //文字 → 数字
        int number = scoreText2[i] - '0';
        // 横10分割
        float frameW = 1.0f / 10.0f;
        //数字のUV座標
        float u = frameW * number;

        DrawSpriteQuad(start2X + i * (width2 - 120.0f), start2Y, width2, height2, 1.0f, 1.0f, 1.0f, 1.0f,
            g_TextureNumber, u, 0.0f, frameW, -1.0f, 0.0f);
    }
}


void AddScore(int score)
{
	g_Score += score;
}

int GetScore()
{
	return g_Score;
}

int SaveScore()
{
    g_SaveScore = g_Score;
    return g_SaveScore;
}