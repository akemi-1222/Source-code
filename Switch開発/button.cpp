//button.cpp
//開発履歴
//2026.06.18  ファイルの作成

//==== インクルード ====
#include "button.h"
#include "sprite.h"
#include "texture.h"
#include "controller.h"

//==== グローバル変数 ====
Float3 g_posButton;           //中心座標
Float2 g_sizeButton;          //横縦サイズ
Float2 g_posTexCoordButton;   //テクスチャ座標（左上）0.0～1.0
Float2 g_sizeTexCoordButton;  //テクスチャサイズ（右上）0.0～1.0
Float4 g_colorButton;         //頂点カラー
unsigned int g_TextureButton; //テクスチャ番号

int g_StartTimer;            //開始からの経過フレーム
bool g_buttonPush;           //押されたか
int g_buttonTimer;           //押された後の時間

//==== 初期化 ====
void InitButton()
{
	//ポリゴンのパラメータの初期化
	//パラメータは各自で好きに編集
	g_posButton = MakeFloat3(0.0f, 400.0f, 0.0f);          //(x, y, z)
	g_sizeButton = MakeFloat2(720.0f, 350.0f);           //(w, h)
	g_posTexCoordButton = MakeFloat2(0.0f, 0.0f);        //(u, v)
	g_sizeTexCoordButton = MakeFloat2(1.0f, 1.0f);       //(tw, th)
	g_colorButton = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);  //(r, g, b, a) 

	g_StartTimer = 0;
	g_buttonPush = false;           
	g_buttonTimer = 0;
	//テクスチャの読み込み
	g_TextureButton = LoadTexture("rom:/buttonstart.tga");
}

//===== 終了処理 ====
void UninitButton()
{
	//テクスチャの開放
	UnloadTexture(g_TextureButton);
}

//==== 更新処理 ====
void UpdateButton()
{
	g_StartTimer++;  //経過時間

	//==== ボタン入力 ====
	if (GetControllerPress(NpadButton::A::Index) && !g_buttonPush)
	{
		g_buttonPush = true;
	}

	//==== タッチスクリーン ====
	if (GetControllerTouchScreen() && g_StartTimer > 30 && !g_buttonPush)
	{
		//デバッグ用
		//std::cout << "X: " << GetControllerTouchScreenPosition().x << "Y: " << GetControllerTouchScreenPosition().y << std::endl;

		if (GetControllerTouchScreenPosition().x < 300 && GetControllerTouchScreenPosition().x > -300 &&
			GetControllerTouchScreenPosition().y < 500 && GetControllerTouchScreenPosition().y > 330)
			g_buttonPush = true;
	}

	if (g_buttonPush)
	{
		g_buttonTimer++;

		//0.2病後に画面遷移
		if (g_buttonTimer > 12)
			StartSceneChange(E_SCENE_GAME);
	}
}

//==== 描画処理 ====
void DrawButton()
{
	float drawW = g_sizeButton.x;
	float drawH = g_sizeButton.y;
	if (g_buttonPush)
	{
		drawW *= 1.1f;
		drawH *= 1.1f;
	}

	//四角形の描画
	DrawSpriteQuad(g_posButton.x, g_posButton.y, drawW, drawH,
		 g_colorButton.x, g_colorButton.y, g_colorButton.z, g_colorButton.w, g_TextureButton, g_posTexCoordButton.x, g_posTexCoordButton.y, g_sizeTexCoordButton.x, g_sizeTexCoordButton.y, 0.0f);
}