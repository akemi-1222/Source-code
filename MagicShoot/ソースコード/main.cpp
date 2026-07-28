//main.cpp
#include <iostream>
using namespace std;
#include "conioex.h"
#include <windows.h>
#include "main.h"

#include "title.h"
#include "map.h"
#include "treasure.h"
#include "press.h"
#include "msg.h"
#include "change.h"
#include "stage1.h"
#include "stage2.h"
#include "key.h"
#include "player.h"
#include "life.h"
#include "enemy.h"
#include "bullet.h"
#include "boss.h"
#include "gameover.h"
#include "clear.h"

//==== 定数・マクロ定義 ====
#define FONTSIZE (10)   //文字サイズ
#define FRAMERATE (1000 / 60)  //フレームレート

//==== プロトタイプ宣言 ====
void Update(void);  //更新処理
void Draw(void);    //描画処理

void ResetAllForNewGameFromOutside(void);   // ★これを追加
static void ResetStageCommon(void);
static void ResetStage1OnEnter(void);
static void ResetStage2OnEnter(void);
static void ResetAllForNewGame(void);

#ifdef _DEBUG
void DispFPS(void); //デバッグ用FPSの表示
#endif

//==== グロバール宣言 ====
int g_nFPS; //FPS
mode g_mode = MODE_TITLE;  //ゲームモード

CHAR_INFO buffer[SCREEN_W * SCREEN_H];  //画面全体の描画バッファ

COLORREF g_ConsolePalette[16];  //パレット

//初期化
bool ShowPress = false;
bool ShowMsg = false;
bool ShowMsg2 = false;
bool ShowMsg3 = false;
bool ShowMsg4 = false;
bool stage1 = false;
bool stage2 = false;
bool map = false;
bool open = false;
bool Boss1Dead = false;
bool Boss2Dead = false;
bool ShowChange = false;
float Lifenum = 0;

//==== メイン ====
int main(void)
{
    int nExecLastTime;  //最終実行時間
    int nCurrentTime;   //現在時刻
    int nFPSLastTime;   //前回FPS表示時間
    int nFrameCount;    //フレームカウント数

    timeBeginPeriod(1); //分解能（1ミリ秒）

    SetColor();  //色の設定
    SetSize();  //画面、文字サイズの設定

    //==== 初期化処理 ====
    //システム時刻の取得
    nFPSLastTime = nExecLastTime = nCurrentTime = timeGetTime();
    nFrameCount = 0;

    //初期化
    InitTitle();
    InitMap();
    InitTreasure();
    InitPress();
    InitMsg();
    InitChange();
    InitStage1();
    InitStage2();
    InitLife();
    InitEnemy();
    InitBullet();
    InitBoss();
    InitKey();
    InitGameOver();
    InitClear();
 

    while (!inport(PK_ESC))  //ESCキーで終了
    {
        nCurrentTime = timeGetTime();  //現在時刻の更新

        //--- FPSの計測 ---
        if (nCurrentTime - nFPSLastTime >= 500)
        {
            g_nFPS = nFrameCount * (1000 / (nCurrentTime - nFPSLastTime));
            nFPSLastTime = nCurrentTime;
            nFrameCount = 0;  //リセット

#ifdef _DEBUG
            DispFPS();
#endif
        }

        //--- フレームレートの管理 ---
        if (nCurrentTime - nExecLastTime > FRAMERATE)
        {//待ち時間経過
            nExecLastTime = nCurrentTime;

            //==== 更新処理 ====
            Update();

            //==== 描画処理 =====
            Draw();

            nFrameCount++;  //FPSカウンタUP
        }
    }

    //==== 終了処理 ====
    EndPlayer();

    cout << "終了します" << endl;
    rewind(stdin);
    getchar();

    return 0;
}

void Update(void)
{
    static mode prevMode = MODE_TITLE;

    //モードが変わった瞬間だけ初期化する
    if (g_mode != prevMode)
    {
        if (g_mode == MODE_MAP || g_mode == MODE_GAME || g_mode == MODE_GAME2)
        {
            InitPlayer(g_mode);
        }
        // ★ステージ入場時に、敵/ボス/弾/ステージをリセット
        if (g_mode == MODE_GAME)
        {
            ResetStage1OnEnter();
        }
        if (g_mode == MODE_GAME2)
        {
            ResetStage2OnEnter();
        }
        //GAMEOVERに入った瞬間
        if (g_mode == MODE_GAMEOVER)
        {
            SetRetryMode(prevMode);  //どこで死んだか保存
            reinport();
        }

        prevMode = g_mode;
    }

    switch (g_mode)
    {
    case MODE_TITLE:
        EndClear();
        UpdateTitle();
        break;
    case MODE_MAP:
        
#ifdef _DEBUG

        if (inport(PK_F))
        {
            getkey1 = true;
            getkey2 = true;
        }

#endif
        EndGameOver();
        EndStage2();
        EndStage1();
        UpdateMap();
        UpdateTreasure();
        UpdatePress();
        UpdatePlayer(g_mode);
        UpdateMsg();
        UpdateChange();
        break;
    case MODE_GAME:
        ShowChange = false;
        EndGameOver();
        EndMap();
        UpdateStage1();
        UpdatePlayer(g_mode);
        UpdateLife();
        UpdateBullet();
        UpdateEnemy();
        UpdateKey();
        UpdateBoss();
        UpdateChange();
        break;
    case MODE_GAME2:
        ShowChange = false;
        EndGameOver();
        EndMap();
        UpdateStage2();
        UpdatePlayer(g_mode);
        UpdateLife();
        UpdateBullet();
        UpdateEnemy();
        UpdateKey();
        UpdateBoss2();
        UpdateChange();
        break;
    case MODE_GAMEOVER:
        EndStage1();
        EndStage2();
        UpdateGameOver();
        break;
    case MODE_CLEAR:
        EndMap();
        if (open) UpdateClear();
        break;
    }
}

void Draw(void)
{
    //バッファクリア
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
    {
        buffer[i].Char.AsciiChar = ' ';
        buffer[i].Attributes = 0;
    }

    switch (g_mode)
    {
    case MODE_TITLE:
        DrawTitle(buffer);
        break;
    case MODE_MAP:
        DrawMap(buffer);
        DrawTreasure(buffer);
        DrawPlayer(buffer);
        if (ShowPress) DrawPress(buffer);
        if (ShowMsg || ShowMsg2 || ShowMsg3 || ShowMsg4) DrawMsg(buffer);
        if (ShowChange) DrawChange();
        break;
    case MODE_GAME:
        DrawStage1(buffer);
        DrawPlayer(buffer);
        DrawLife(buffer);
        DrawBullet(buffer);
        DrawEnemy(buffer);
        DrawBoss(buffer);
        if (Boss1Dead) DrawKey(buffer);
        break;
    case MODE_GAME2:
        DrawStage2(buffer);
        DrawPlayer(buffer);
        DrawLife(buffer);
        DrawBullet(buffer);
        DrawEnemy(buffer);
        DrawBoss(buffer);
        if (Boss2Dead) DrawKey(buffer);
        break;
    case MODE_GAMEOVER:
        DrawGameOver(buffer);
        break;
    case MODE_CLEAR:
        if (open) DrawClear(buffer);
        DrawMap(buffer);
        DrawTreasure(buffer);   // 宝箱なども見せたいなら
        DrawPlayer(buffer);     // プレイヤーも残したいなら（不要なら消してOK）
        DrawClear(buffer);      // その上に clear.bmp を重ねる
        break;
    }

    //バッファを最後に一括描画
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    SMALL_RECT rect = { 0,0,SCREEN_W - 1,SCREEN_H - 1 };
    COORD size = { SCREEN_W, SCREEN_H };
    COORD pos = { 0,0 };

    WriteConsoleOutput(hConsole, buffer, size, pos, &rect);
}

void SetMode(mode data)
{
    g_mode = data;
}

//クリア後に最初からやり直す用
void ResetAllForNewGameFromOutside(void)
{
    ResetAllForNewGame();   // ←さっき作った内部リセット関数を呼ぶ
}

static void ResetStageCommon(void)
{
    // 弾/敵/ボス/鍵の「表示フラグ」などをステージ入場ごとに初期化
    InitBullet();
    InitEnemy();
    InitBoss();

    // 「鍵を倒したら出す」系は入場時に消す（所持フラグ getkey は消さない）
    key1 = false;
    key2 = false;

    // もしステージ側で canScroll を使うなら入場時 true
    canScroll = true;
}

static void ResetStage1OnEnter(void)
{
    ResetStageCommon();
    InitStage1();

    // ステージ1を「入り直したらボスも復活」させたいなら死亡フラグを戻す
    Boss1Dead = false;
}

static void ResetStage2OnEnter(void)
{
    ResetStageCommon();
    InitStage2();

    Boss2Dead = false;
}

static void ResetAllForNewGame(void)
{
    // 「最初からやり直す」時の全リセット
    ShowPress = false;
    ShowMsg = false;
    ShowMsg2 = false;
    ShowMsg3 = false;
    ShowMsg4 = false;

    stage1 = false;
    stage2 = false;
    map = false;
    open = false;

    Boss1Dead = false;
    Boss2Dead = false;

    ShowChange = false;

    Lifenum = 0;

    //鍵所持もリセットしたいならここで
    getkey1 = false;
    getkey2 = false;

    // 各種初期化（必要なものだけでOK）
    InitMap();
    InitTreasure();
    InitPress();
    InitMsg();
    InitChange();
    InitStage1();
    InitStage2();
    InitLife();
    InitEnemy();
    InitBullet();
    InitBoss();
    InitKey();
}

void SetSize()
{
    // カーソル非表示
    setcursortype(NOCURSOR);

    // 文字サイズ固定
   // ※ 5～72 の範囲
    fontsize(FONTSIZE);//20

    // 画面サイズ固定（横 × 縦）
    width(SCREEN_W, SCREEN_H);

    // 画面クリア
    clrscr();
}

void SetColor()
{
    clrscr();

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFOEX info = { 0 };
    info.cbSize = sizeof(CONSOLE_SCREEN_BUFFER_INFOEX);

    //現在の設定を取得
    GetConsoleScreenBufferInfoEx(hOut, &info);

    //色番号の変更（設定)
    info.ColorTable[0]  = RGB( 15,  33,  22);  //黒
    info.ColorTable[1]  = RGB( 16,  50, 110);  //青（濃）
    info.ColorTable[2]  = RGB( 22,  70, 154);  //青（中）
    info.ColorTable[3]  = RGB( 19, 110, 171);  //青（薄）
    info.ColorTable[4]  = RGB( 24,  57,  50);  //緑（濃）
    info.ColorTable[5]  = RGB( 43, 148,  46);  //緑（薄）
    info.ColorTable[6]  = RGB(112, 212, 159);  //青緑（濃）
    info.ColorTable[7]  = RGB(144, 242, 133);  //青緑（薄）
    info.ColorTable[8]  = RGB(102,  19,  21);  //赤（濃）
    info.ColorTable[9]  = RGB(196,  23,  46);  //赤（薄）
    info.ColorTable[10] = RGB(255, 201,  14);  //黄
    info.ColorTable[11] = RGB(255, 199, 182);  //肌
    info.ColorTable[12] = RGB( 64,  41,  29);  //茶
    info.ColorTable[13] = RGB( 70,  47,  82);  //紫
    info.ColorTable[14] = RGB(164, 166, 133);  //白（濃）
    info.ColorTable[15] = RGB(215, 217, 174);  //白（薄）

    // 設定を反映
    SetConsoleScreenBufferInfoEx(hOut, &info);

    //パレット保存
    for (int i = 0; i < 16; i++)
    {
        g_ConsolePalette[i] = info.ColorTable[i];
    }
}

//BMPの色が完全一致で表示
unsigned char ColorToIndex(COLORREF col)
{
    for (int i = 0; i < 16; i++)
    {
        if (col == g_ConsolePalette[i])
            return (unsigned char)i;
    }
    return 0;
}


#ifdef _DEBUG
void DispFPS(void)
{
    gotoxy(1, 1);
    cout << "FPS:" << g_nFPS;
}
#endif