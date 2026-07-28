#pragma once
//開発履歴
//2025.05.15  四角形描画関数にテクスチャ情報を追加
//2025.05.29  四角形描画関数にfloat型の引数（角度）を追加

// プロトタイプ宣言
void InitSprite();
void UninitSprite();

void DrawSpriteQuad(float x, float y, float width, float height, float r, float g, float b, float a, unsigned int textNo, float u, float v, float tw, float th, float angle);

void DrawSpriteTriangle(float x1, float y1, float x2, float y2, float x3, float y3, float r, float g, float b, float a);

