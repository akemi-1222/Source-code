//player.cpp
//開発履歴
//2026.06.12  星との当たり判定 / アニメーションの実装 / 向きの判定
//2026.06.15  画面内の移動
//2026.06.15  スペシャルスキルの導入
//2026.06.16  スキルバーの調整
//2026.06.18  スキルの種類を追加・ランダム化

//==== インクルード ====
#include "player.h"
#include "sprite.h"
#include "texture.h"
#include "controller.h"
#include "score.h"

//==== グローバル変数 ====
//加速度センサー用
Float3 g_accPlayer;           //現在の加速度保存用
Float3 g_accPlayerNew;        //直前フレームの加速度保存用

//ジャイロセンサー用
Float3 g_gyroPlayer = MakeFloat3(0.0f, 0.0f, 0.0f);

Float3 g_posPlayer;           //中心座標
Float2 g_sizePlayer;          //横縦サイズ
Float2 g_posTexCoordPlayer;   //テクスチャ座標（左上）0.0～1.0
Float2 g_sizeTexCoordPlayer;  //テクスチャサイズ（右上）0.0～1.0
Float4 g_colorPlayer;         //頂点カラー
float  g_anglePlayer;         //回転角度（0°～ 360°）
float  g_speedPlayer;         //プレイヤーの速度
const int g_maxFramePlayer = 8;  //総フレーム数
const int g_frameSpeedPlayer = 7;  //速度
int g_framePlayer;            //現在フレーム
int g_timerPlayer;            //アニメーションタイマー
unsigned int g_TexturePlayer; //テクスチャ番号
bool g_rightPlayer;            //右向きかを管理するフラグ

//スペシャルスキル用
bool g_SpecialReady;           //発動可能か
bool g_SpecialActive;          //発動中か
int g_SpecialTimer;            //発動時間
int g_SkillGauge;              //スキルゲージ
const int g_SpecialTime = 180; //3秒(60FPS)

//分身用（スペシャルスキル）
bool g_cloneActive;           //分身フラグ

//==== スキルの種類 ====
enum SPECIAL_SKILL
{
	SKILL_BIG = 0,  //巨大化
	SKILL_SPEED,    //スピードアップ
	SKILL_JUMBOSTAR, //ジャンボスター
	SKILL_CLONE,    //分身
	SKILL_MAX
};

SPECIAL_SKILL g_SkillType;  //現在のスキル
SPECIAL_SKILL g_PrevSkillType;  //前回のスキル

//==== プロトタイプ宣言 ====
void InitPlayer();    //初期化
void UninitPlayer();  //終了処理
void UpdatePlayer();  //更新処理
void DrawPlayer();    //描画処理

//==== 初期化 ====
void InitPlayer()
{
	//ポリゴンのパラメータの初期化
	//パラメータは各自で好きに編集
	g_posPlayer = MakeFloat3(0.0f, SCREEN_HEIGHT / 2 - 100.0f, 0.0f);  //(x, y, z)
	g_sizePlayer = MakeFloat2(400.0f, 400.0f);           //(w, h)
	g_posTexCoordPlayer = MakeFloat2(0.0f, 0.0f);        //(u, v)
	g_sizeTexCoordPlayer = MakeFloat2(1.0f, 1.0f);       //(tw, th)
	g_colorPlayer = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);  //(r, g, b, a) 
	g_anglePlayer = 0.0f;                               //角度
	g_speedPlayer = 5.0f;
	//アニメーション用
	g_framePlayer = 0;            
	g_timerPlayer = 0;    
	g_rightPlayer = true;
	//スペシャルスキル用
	g_SpecialReady = false;          
	g_SpecialActive = false;         
	g_SpecialTimer = 0;
	g_SkillGauge = 0;
	g_cloneActive = false;

	//テクスチャの読み込み
	g_TexturePlayer = LoadTexture("rom:/witch_run.tga");

	//ランダムなスキルを設定
	g_SkillType = (SPECIAL_SKILL)(rand() % SKILL_MAX);
	g_PrevSkillType = g_SkillType;
}

//===== 終了処理 ====
void UninitPlayer()
{
	//テクスチャの開放
	UnloadTexture(g_TexturePlayer);
}

//==== 更新処理 ====
void UpdatePlayer()
{
	//==== 加速度センサー・ジャイロセンサー ====
	g_accPlayerNew = g_accPlayer;  //加速度を更新する前に直前フレーム情報へ値を退避
	g_accPlayer = GetControllerRightAcceleration();  //現在の加速を取得
	
	//直前フレームからの加速度の増加量をローカル変数へ代入
	Float3 acc = MakeFloat3(g_accPlayer.x - g_accPlayerNew.x,
							g_accPlayer.y - g_accPlayerNew.y,
							g_accPlayer.z - g_accPlayerNew.z);

	if ((acc.x < -0.5f || 0.5 < acc.x) && GetControllerPress(NpadButton::A::Index) && g_SpecialReady && !g_SpecialActive)
	{
		Float3 acc = GetControllerRightAcceleration();

		if (fabs(acc.x) > 5.0f)
		{
			g_SpecialActive = true;
			g_SpecialReady = false;

			//ゲージ消費
			g_SkillGauge = 0;

			g_SpecialTimer = g_SpecialTime;

			switch (g_SkillType)
			{
			case SKILL_BIG:
				//巨大化
				g_sizePlayer.x = 700.0f;
				g_sizePlayer.y = 700.0f;
				break;
			case SKILL_SPEED:
				//スピードアップ
				g_speedPlayer = 17.0f;
				break;
			case SKILL_JUMBOSTAR:
				//ジャンボスター
				//スター側で処理
				break;
			case SKILL_CLONE:
				//分身
				g_cloneActive = true;
				break;
			}
		}

		SetControllerRightVibration(16); //joyconの振動

	}
	//NN_LOG("gyro angle : x = %.2f, y = %.2f \n", g_gyroPlayer.x, g_gyroPlayer.y);

	//==== アナログスティック ====
	Float2 moveSpeed;
	bool isMove = false;

	moveSpeed = GetControllerLeftStick();

	g_posPlayer.x += moveSpeed.x * g_speedPlayer;

	if (g_posPlayer.x > SCREEN_WIDTH / 2 - 100.0f)
		g_posPlayer.x = SCREEN_WIDTH / 2 - 100.0f;

	if (g_posPlayer.x < -SCREEN_WIDTH / 2 + 100.0f)
		g_posPlayer.x = -SCREEN_WIDTH / 2 + 100.0f;

	if (moveSpeed.x > 0.1f)
	{
		g_rightPlayer = true;
		isMove = true;
	}
	else if (moveSpeed.x < -0.1f)
	{
		g_rightPlayer = false;
		isMove = true;
	}
		
	//==== ボタン入力 ====
	if (GetControllerPress(NpadButton::Right::Index))
	{
		g_posPlayer.x += 5.0f;  //移動させたい量
		g_rightPlayer = true;
		isMove = true;
	}
	if (GetControllerPress(NpadButton::Left::Index))
	{
		g_posPlayer.x += -5.0f;  //移動させたい量
		g_rightPlayer = false;
		isMove = true;
	}

	//プレイヤーが動いてたらアニメーション更新
	if (isMove)
	{
		g_timerPlayer++;

		if (g_timerPlayer >= g_frameSpeedPlayer)
		{
			g_timerPlayer = 0;

			g_framePlayer++;

			if (g_framePlayer >= g_maxFramePlayer)
			{
				g_framePlayer = 0;
			}
		}
	}
	else 
	{
		//動いてないときは1コマ目
		g_framePlayer = 0;
		g_timerPlayer = 0;
	}

	//==== タッチスクリーン ====
	//if (GetControllerTouchScreen())
	//{
		//g_posPlayer.x = GetControllerTouchScreenPosition().x;
	//}
	
	if (g_SpecialActive)
	{
		g_SpecialTimer--;

		if (g_SpecialTimer <= 0)
		{
			g_SpecialActive = false;

			switch (g_SkillType)
			{
			case SKILL_BIG:
				g_sizePlayer.x = 400.0f;
				g_sizePlayer.y = 400.0f;
				break;
			case SKILL_SPEED:
				g_speedPlayer = 7.0f;
				break;
			case SKILL_CLONE:
				g_cloneActive = false;
				break;
			}

			//今のスキルを保存
			g_PrevSkillType = g_SkillType;

			do
			{
				//次回スキルをランダムにする
				g_SkillType = (SPECIAL_SKILL)(rand() % SKILL_MAX);
			} while (g_SkillType == g_PrevSkillType);
			
		}
	}
}

//==== 描画処理 ====
void DrawPlayer()
{
	//向きを変える
	float drawWidth = g_sizePlayer.x;

	if (!g_rightPlayer)
		drawWidth = -drawWidth;

	//スプライトシート１コマ分の幅
	float frameH = 1.0f / g_maxFramePlayer;

	float v = frameH * g_framePlayer;

	//四角形の描画
	DrawSpriteQuad(g_posPlayer.x, g_posPlayer.y, drawWidth, g_sizePlayer.y,
		g_colorPlayer.x, g_colorPlayer.y, g_colorPlayer.z, g_colorPlayer.w, g_TexturePlayer, g_posTexCoordPlayer.x, v, g_sizeTexCoordPlayer.x, frameH, g_anglePlayer);

	if (g_cloneActive)
	{
		// 左分身
		DrawSpriteQuad(g_posPlayer.x - 350.0f, g_posPlayer.y, drawWidth, g_sizePlayer.y,
			g_colorPlayer.x, g_colorPlayer.y, g_colorPlayer.z, 0.8f, g_TexturePlayer, g_posTexCoordPlayer.x, v, g_sizeTexCoordPlayer.x, frameH, g_anglePlayer);

		// 右分身
		DrawSpriteQuad(g_posPlayer.x + 350.0f, g_posPlayer.y, drawWidth, g_sizePlayer.y,
			g_colorPlayer.x, g_colorPlayer.y, g_colorPlayer.z, 0.8f, g_TexturePlayer, g_posTexCoordPlayer.x, v, g_sizeTexCoordPlayer.x, frameH, g_anglePlayer);
		
	}
}

int GetSkillGauge()
{
	return g_SkillGauge;
}

void AddSkillGauge()
{
	//発動中は増えない
	if (g_SpecialActive)
		return;

	//発動可能中も増えない
	if (g_SpecialReady)
		return;

	g_SkillGauge++;
	if (g_SkillGauge >= 7)
	{
		g_SkillGauge = 7;
		g_SpecialReady = true;
	}
}

bool IsSpecialReady()
{
	return g_SpecialReady;
}

bool IsSpecialActive()
{
	return g_SpecialActive;
}

Float3 GetPlayerPos()
{
	return g_posPlayer;
}

Float2 GetPlayerSize()
{
	return g_sizePlayer;
}

bool IsJumboStar()
{
	return g_SpecialActive &&
		g_SkillType == SKILL_JUMBOSTAR;
}

bool IsCloneActive()
{
	return g_cloneActive;
}