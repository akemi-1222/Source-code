//開発履歴
//2025.05.15  四角形描画関数にテクスチャ情報を追加
//2025.05.29  四角形描画関数にfloat型の引数（角度）を追加


#include "main.h"
#include "texture.h"
#include "sprite.h"

unsigned int	g_SpriteVertexArrayObject;
unsigned int	g_SpriteVertexBuffer;

void InitSprite()
{
	glGenVertexArrays(1, &g_SpriteVertexArrayObject);
	glBindVertexArray(g_SpriteVertexArrayObject);

	glEnableVertexArrayAttrib(g_SpriteVertexArrayObject, 0);
	glEnableVertexArrayAttrib(g_SpriteVertexArrayObject, 1);
	glEnableVertexArrayAttrib(g_SpriteVertexArrayObject, 2);

	glVertexAttribFormat(0, 3, GL_FLOAT, GL_FALSE, 0);
	glVertexAttribFormat(1, 4, GL_FLOAT, GL_FALSE, sizeof(Float3));
	glVertexAttribFormat(2, 2, GL_FLOAT, GL_FALSE, sizeof(Float3) + sizeof(Float4));

	glVertexAttribBinding(0, 0);
	glVertexAttribBinding(1, 0);
	glVertexAttribBinding(2, 0);

	glGenBuffers(1, &g_SpriteVertexBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(VERTEX_3D) * 4, 0, GL_DYNAMIC_DRAW);

	glBindVertexArray(0);

}


void UninitSprite()
{
	glDeleteVertexArrays(1, &g_SpriteVertexArrayObject);
	glDeleteBuffers(1, &g_SpriteVertexBuffer);
}


// 三角形の描画
void DrawSpriteTriangle(float x1,float y1, float x2, float y2, float x3, float y3, float r, float g, float b, float a)
{
	//
	//頂点情報
	VERTEX_3D vertexTriangle[3];

	// 頂点座標のセット
	vertexTriangle[0].Position = MakeFloat3(x1, y1, 0.0f);  //左上
	vertexTriangle[1].Position = MakeFloat3(x2, y2, 0.0f);   //左下
	vertexTriangle[2].Position = MakeFloat3(x3, y3, 0.0f);   //右上

	// 色のセット
	vertexTriangle[0].Color = MakeFloat4(r, g, b, a);
	vertexTriangle[1].Color = MakeFloat4(r, g, b, a);
	vertexTriangle[2].Color = MakeFloat4(r, g, b, a);

	// テクスチャ座標のセット(テクスチャ座標については今後の授業で登場予定)
	SetTexture(NULL);
	vertexTriangle[0].TexCoord = MakeFloat2(0.0f, 0.0f);
	vertexTriangle[1].TexCoord = MakeFloat2(0.0f, 0.0f);
	vertexTriangle[2].TexCoord = MakeFloat2(0.0f, 0.0f);

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(VERTEX_3D) * 3, vertexTriangle);

	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));

	glDrawArrays(GL_TRIANGLES, 0, 3);

	glBindVertexArray(0);

}


// 四角形の描画
void DrawSpriteQuad(float x, float y, float w, float h, float r, float g, float b, float a, unsigned int textNo, float u, float v, float tw, float th, float angle)
{
	//頂点情報
	VERTEX_3D vertexQuad[4];

	//回転後座標用
	float rad = nn::util::DegreeToRadian(angle);  //角度をラジアン値に変換
	Float3 pos[4];  //回転後座標格納用

	pos[0].x = -w * 0.5f * cosf(rad) - (-h * 0.5f) * sinf(rad);
	pos[0].y = -w * 0.5f * sinf(rad) + (-h * 0.5f) * cosf(rad);
	pos[1].x = -w * 0.5f * cosf(rad) - ( h * 0.5f) * sinf(rad);
	pos[1].y = -w * 0.5f * sinf(rad) + ( h * 0.5f) * cosf(rad);
	pos[2].x =  w * 0.5f * cosf(rad) - (-h * 0.5f) * sinf(rad);
	pos[2].y =  w * 0.5f * sinf(rad) + (-h * 0.5f) * cosf(rad);
	pos[3].x =  w * 0.5f * cosf(rad) - ( h * 0.5f) * sinf(rad);
	pos[3].y =  w * 0.5f * sinf(rad) + ( h * 0.5f) * cosf(rad);

	//座標のセット（回転後の座標）
	vertexQuad[0].Position = MakeFloat3(x + pos[0].x, y + pos[0].y, 0.0f);  //左上
	vertexQuad[1].Position = MakeFloat3(x + pos[1].x, y + pos[1].y, 0.0f);  //左上
	vertexQuad[2].Position = MakeFloat3(x + pos[2].x, y + pos[2].y, 0.0f);  //左上
	vertexQuad[3].Position = MakeFloat3(x + pos[3].x, y + pos[3].y, 0.0f);  //左上

	//// 頂点座標のセット
	//vertexQuad[0].Position = MakeFloat3(x - w / 2, y - h / 2, 0.0f);  //左上
	//vertexQuad[1].Position = MakeFloat3(x - w / 2, y + h / 2, 0.0f);  //左下
	//vertexQuad[2].Position = MakeFloat3(x + w / 2, y - h / 2, 0.0f);  //右上
	//vertexQuad[3].Position = MakeFloat3(x + w / 2, y + h / 2, 0.0f);  //右下

	// 色のセット
	vertexQuad[0].Color = MakeFloat4(r, g, b, a);
	vertexQuad[1].Color = MakeFloat4(r, g, b, a);
	vertexQuad[2].Color = MakeFloat4(r, g, b, a);
	vertexQuad[3].Color = MakeFloat4(r, g, b, a);

	// テクスチャ座標のセット(テクスチャ座標については今後の授業で登場予定)
	SetTexture(textNo);
	vertexQuad[0].TexCoord = MakeFloat2(u, v);
	vertexQuad[1].TexCoord = MakeFloat2(u, v + th);
	vertexQuad[2].TexCoord = MakeFloat2(u + tw, v);
	vertexQuad[3].TexCoord = MakeFloat2(u + tw, v + th);

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(VERTEX_3D) * 4, vertexQuad);

	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glBindVertexArray(0);

}
