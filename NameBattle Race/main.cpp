//main.cpp

#include "conioex.h"
#include <iostream>
using namespace std;

#include "player.h"

//==== 定数・マクロ定義 ====
#define SCREEN_W (50)  //画面の横の長さ
#define SCREEN_H (20)  //画面の縦の長さ
#define RACESTART_H (6)  //レースを描き始める位置
#define RACESIZE_H (100)  // レース全体の長さ
#define RACEFINISH_H (5) //レースが終わった時に残る長さ
#define RACELIMIT (2)  //レースが終わる場所
#define FRAMERATE (1000 / 60)  //フレーム速度の設定
#define MAX_NAME (8)  //名前の最大文字数
#define MAX_PLAYER (2)  //ゲーム内のプレイヤー数（自分と敵）

#define DOT_SIZE_X (4)
#define DOT_SIZE_Y (5)

typedef struct
{
    char szName[MAX_NAME + 1];  //名前
    float fSpeed;                 //スピード
    int nLife;                  //ライフ
    int nColor;                 //色
}PLAYER;

//==== プロトタイプ宣言 ====
void SetSize(); //画面、文字サイズ設定
void Title();  //タイトル
void InputData(PLAYER*);  //名前の入力・ステータスの設定
void OutputData(PLAYER*);  //ステータスの出力
void Race(PLAYER*);  //レースの描写
void SetBackground(); //背景の設定

void Draw(void);  //プレイヤーの描写
void PlayerMove();  //プレイヤーの動き

//==== ドット絵 ====
int BackgroundDot[SCREEN_H][SCREEN_W / 2] =
{
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 3, 3, 3, 3,15,15,15,15, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,15,15,15, 3, 3, 3, 3},
    { 2, 3, 3,15,15,15,15,15,15, 3, 3, 3, 3, 3, 3, 3,15,15,15,15,15,15, 3, 3, 3},
    { 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,15,15,15,15,15,15,15, 3, 3, 2},
    { 2, 2, 2, 2, 3, 3, 3, 2, 2, 2, 3, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2},
    { 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 ,0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

int TitleDot[4][SCREEN_W / 2] =  
{
    {15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15},
    { 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0},
    {15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15},
    { 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0,15, 0}
};

//==== メイン ====
int main(void)
{  
    PLAYER aPlayer[MAX_PLAYER];

    timeBeginPeriod(1); //分解能（1ミリ秒）
    setcursortype(NOCURSOR); //カーソル非表示

    InitPlayer();

    SetSize();
    Title();
    InputData(aPlayer);
    SetBackground();
    OutputData(aPlayer);
    Race(aPlayer);

    rewind(stdin);
    getchar();

    return 0;
}

void SetSize()
{
    // 画面サイズ固定（横 × 縦）
    width(SCREEN_W, SCREEN_H);

    // 文字サイズ固定
    // ※ 5～72 の範囲
    fontsize(30);

    // 画面クリア
    clrscr();

    // カーソル非表示
    setcursortype(NOCURSOR);

}

void Title()
{
    //サウンド
    INT_PTR nMP3Handle;

    char fileMP3[50] = "RaceTitle.mp3";
    nMP3Handle = opensound(fileMP3);    // オープン＆初期化
    if (nMP3Handle == 0)
    {
        printf("Waveファイルの再生準備に失敗しました。\n");
        exit(0);
    }
    playsound(nMP3Handle, 0);	// 再生(1度のみ)

    //背景を薄い青色にする
    textbackground(LIGHTGRAY);
    clrscr();

    //白黒背景表示
    for (int x = 0; x < SCREEN_W / 2; x++)
    {
        for (int y = 0; y < 4; y++)
        {
            //ドット絵表示
            int c = TitleDot[y][x];
            textattr(c * 16);
            textcolor(c);
            gotoxy(x * 2 + 1, y + 1);
            printf("  ");
             
        }
        msleep(50);
    }

    textattr(RED |LIGHTGRAY << 4);  //色の設定

    static char szTitle[5][130] =
    {
        "■■■   ■■■  ",
        "■   ■ ■    ■ ",
        "■■■  ■■■■ ",
        "■ ■   ■    ■ ",
        "■　 ■ ■    ■ "
    };

    static char szTitle2[5][130] =
    {
        "■■■■ ■■■■ ",
        "■       ■       ",
        "■       ■■■   ",
        "■       ■       ",
        "■■■■ ■■■■ "
    };

    //RACEの文字を表示（右・左から）
    for (int a = 1,c = 34; a < 10 && c > 25; a++ ,c--)
    {
        for (int b = 0; b < 5; b++)
        {
            gotoxy(a, b + 6);
            cout << szTitle[b] << endl;
        }
        for (int d = 0; d < 5; d++)
        {
            gotoxy(c, d + 6);
            cout << szTitle2[d] << endl;
        }
        msleep(80);
    }

    //文字の表示（同時に表示するため）
    textcolor(BLUE);
    gotoxy(20, 13);
    cout << "-----------";
    gotoxy(20, 14);
    cout << "PRESS ENTER";
    gotoxy(20, 15);
    cout << "-----------";
    gotoxy(18, 19);
    textcolor(BLACK);
    cout << "☆NAME BATTLE☆";
    //文字のアニメーション
    while (1)
    {
        textcolor(BLUE);
        gotoxy(20, 13);
        cout << "-----------";
        gotoxy(20, 14);
        cout << "PRESS ENTER";
        gotoxy(20, 15);
        cout << "-----------";
        msleep(150);
        gotoxy(18, 19);
        textcolor(BLACK);
        cout << "☆NAME BATTLE☆";
        msleep(350);

        gotoxy(20, 13);
        cout << "           ";
        gotoxy(20, 14);
        cout << "           ";
        gotoxy(20, 15);
        cout << "           ";
        msleep(50);
        gotoxy(18, 19);
        textcolor(BLACK);
        cout << "★NAME BATTLE★";
        msleep(150);

        if (_kbhit() != 0) //何かキー押されたら画面切り替えを行う
        {
            textcolor(2); //文字色を紫にする
            gotoxy(20, 13);
            cout << "-----------";
            gotoxy(20, 14);
            cout << "PRESS ENTER";
            gotoxy(20, 15);
            cout << "-----------";
            msleep(800);
            stopsound(nMP3Handle);	    // 停止
            closesound(nMP3Handle);	// 停止＆クローズ
            break;
        }

    }

    rewind(stdin);
    getchar();
}

void InputData(PLAYER* pPlayer)
{
    //サウンド
    INT_PTR nMP3Handle;

    char fileMP3[50] = "RaceInput.mp3";
    nMP3Handle = opensound(fileMP3);    // オープン＆初期化
    if (nMP3Handle == 0)
    {
        printf("Waveファイルの再生準備に失敗しました。\n");
        exit(0);
    }
    playsound(nMP3Handle, 0);	// 再生(1度のみ)

    //背景を薄い青色にする
    textbackground(LIGHTGRAY);
    clrscr();

    textcolor(BLACK); 
    gotoxy(8, 2);
    cout << "ドライバーの名前を入力してください";
    gotoxy(16, 3);
    cout << "(１から８文字まで）";
    gotoxy(6, 7);cout << "★プレイヤー";
    gotoxy(25, 8);cout << "--------";
    gotoxy(6, 11);cout << "★エネミー";
    gotoxy(25, 12);cout << "--------";
    gotoxy(23, 17);cout << "START!";
    
    for (int i = 0; i < MAX_PLAYER; i++, pPlayer++)
    {
        int len = 0;
        int key;

        setcursortype(NORMALCURSOR);  //カーソル表示
        gotoxy(25, 7 + i * 4);

        // 初期化
        for (int j = 0; j <= MAX_NAME; j++)
            pPlayer->szName[j] = '\0';

        while (true)
        {
            key = getch();

            if (key == '\r')  //Enterキーで確定
            {
                break;
            }
            else if (key == '\b')  //BackSpaceで一文字削除
            {
                if (len > 0)
                {
                    len--;
                    pPlayer->szName[len] = '\0';
                    cout << "\b \b";
                }
            }
            //アルファベット文字（８文字まで）
            else if (len < MAX_NAME && key >= 32 && key <= 126)  
            {
                pPlayer->szName[len++] = (char)key;
                cout << (char)key;
            }
        }

        pPlayer->fSpeed = (pPlayer->szName[0] % 201) / 100.0f;  //スピード計算
        pPlayer->nLife = strlen(pPlayer->szName) % 3;  //ライフ計算
        if (pPlayer->nLife == 0) pPlayer->nLife = 1;  //ライフが最初から０にならないように
        pPlayer->nColor = (pPlayer->szName[0] + pPlayer->szName[2] * 100) % 16; //色の計算
        //黒・薄い灰色・濃い灰色以外の色にするため
        if (pPlayer->nColor == 0) pPlayer->nColor = pPlayer->nColor + 2;
        if (pPlayer->nColor == 7) pPlayer->nColor = pPlayer->nColor + 2;
        if (pPlayer->nColor == 8) pPlayer->nColor = pPlayer->nColor + 2;

        //ドライバーの色設定
        textcolor(pPlayer->nColor);
        if (i == 0)
        {
            gotoxy(6, 7);cout << "★プレイヤー";
            SetPlayerColor(pPlayer->nColor);
        }
        else
        {
            gotoxy(6, 11);cout << "★エネミー";
            SetEnemyColor(pPlayer->nColor);
        }
        textcolor(BLACK);
        
    }
    setcursortype(NOCURSOR);  //カーソル非表示

    //白黒背景表示
    for (int x = 0, xx = 25; x < SCREEN_W / 2 && xx > 0; x++, xx--)
    {
        for (int y = 0,cnt = 0; y < 2; y++,++cnt)
        {
            //ドット絵表示
            int c = TitleDot[y][x];
            textattr(c * 16);
            textcolor(c);
            gotoxy(x * 2 + 1, y + 15);
            printf("  ");

            gotoxy(xx * 2 - 1, y + 18);
            printf("  ");
        }
        msleep(50);
    }

    textattr(RED | LIGHTGRAY << 4);  //色の設定
    gotoxy(23, 17);cout << "START!";
    msleep(1000);
    stopsound(nMP3Handle);	    // 停止
    closesound(nMP3Handle);	// 停止＆クローズ

    rewind(stdin);
}

void OutputData(PLAYER* pPlayer)
{
    for (int i = 0; i < MAX_PLAYER; i++, pPlayer++)
    {
        textattr(pPlayer->nColor | BLACK << 4);  //色の設定
        gotoxy(2 + i * 25, 18); cout << pPlayer->szName;
        gotoxy(12 + i * 25, 19); cout << "SPEED: " << pPlayer->fSpeed * 100;
        gotoxy(12 + i * 25, 20); cout << " LIFE: " << pPlayer->nLife;
    }
}

void Race(PLAYER* pPlayer)
{
    //サウンド
    INT_PTR nMP3Handle;

    char fileMP3[50] = "Race.mp3";
    nMP3Handle = opensound(fileMP3);    // オープン＆初期化
    if (nMP3Handle == 0)
    {
        printf("Waveファイルの再生準備に失敗しました。\n");
        exit(0);
    }
    playsound(nMP3Handle, 0);	// 再生(1度のみ)

    //スクロール量
    float playerScroll = 0.0f;
    float enemyScroll = 0.0f;

    //レースの進む速さ
    float playerSpeed = pPlayer[0].fSpeed;  // プレイヤー
    float enemySpeed = pPlayer[1].fSpeed;  // エネミー

    //レースの進行位置
    int playerLine = 0;
    int enemyLine = 0;


    int Road[RACESIZE_H] =
    {
        5,5,5,5,5,5,4,3,3,3,
        3,3,4,5,5,3,3,4,5,5,
        6,7,7,7,6,6,6,5,5,5,
        5,6,6,7,7,8,8,8,8,7,
        7,6,6,6,6,5,5,5,5,4,
        4,3,3,3,3,4,4,5,5,5,
        5,6,6,6,7,7,7,6,6,5,
        5,5,6,6,7,7,8,8,8,7,
        7,7,6,6,6,6,5,5,5,5,
        4,4,4,5,5,5,5,5,5,5
    };

    bool isHit = false;   // このレースラインで当たったか
    int pLine = -1;

    //無敵時間
    DWORD iTime = 0;
    const DWORD I_TIME = 3500; // 1.5秒

    //ゴール条件
    while (playerLine < RACESIZE_H|| enemyLine < RACESIZE_H)
    {
        //無敵時間判定
        bool isInvincible = false;
        if (iTime != 0)
        {
            if (timeGetTime() - iTime < I_TIME)
                isInvincible = true;
            else
                iTime = 0; // 無敵終了
        }

        //スクロール更新
        playerScroll += playerSpeed;
        enemyScroll += enemySpeed;

        if (playerScroll >= 1.0f)
        {
            playerLine += (int)playerScroll;
            playerScroll -= (int)playerScroll;
        }

        if (enemyScroll >= 1.0f)
        {
            enemyLine += (int)enemyScroll;
            enemyScroll -= (int)enemyScroll;
        }

        //ラインに入ったら当たり判定リセット
        if (playerLine != pLine)
        {
            isHit = false;
            pLine = playerLine;
        }

        //画面消去
        for (int y = RACESTART_H; y < SCREEN_H - RACELIMIT; y++)
        {
            for (int x = 1; x <= SCREEN_W; x += 2)
            {
                gotoxy(x, y);
                cout << "  ";
            }
        }

        //レース描画
        for (int i = 0; i < SCREEN_H; i++)
        {
            int y = RACESTART_H + i;
            if (y >= SCREEN_H - RACELIMIT) continue;

            //プレイヤーのレース
            int pNum = playerLine - i;
            if (pNum >= 0 && pNum < RACESIZE_H)
            {
                int stripe = (pNum / 2) % 2;
                int color = (stripe == 0) ? WHITE : RED;
                textattr(color | DARKGRAY << 4);

                gotoxy(Road[pNum], y);
                cout << "■";
                gotoxy(Road[pNum] + 15, y);
                cout << "■";

                //当たり判定
                int race1X = Road[pNum];
                int race2X = Road[pNum] + 15;
                int playerX = (int)GetPlayerX() + DOT_SIZE_X;

                if (!isInvincible && !isHit && abs(playerX - race1X) <= 2 || abs(playerX - race2X) <= 2)
                {
                    pPlayer[0].nLife--;
                    if (pPlayer[0].nLife < 0)
                        pPlayer[0].nLife = 0;

                    iTime = timeGetTime(); // 無敵開始
                    isHit = true;

                    OutputData(pPlayer); // ライフ表示更新
                }
            }

            //敵のレース
            int eNum = enemyLine - i;
            if (eNum >= 0 && eNum < RACESIZE_H)
            {
                int stripe = (eNum / 2) % 2;
                int color = (stripe == 0) ? WHITE : RED;
                textattr(color | DARKGRAY << 4);

                gotoxy(Road[eNum] + 25, y);
                cout << "■";
                gotoxy(Road[eNum] + 40, y);
                cout << "■";

                int enemyX = Road[eNum] + 30;
                UpdateEnemy(enemyX);
            }

        }

        // プレイヤーの描写
        UpdatePlayer();
        Draw();

        static char szGoal[5][130] =
        {
            "■■■■  ■■■   ■■■  ■       ",
            "■       ■    ■ ■    ■ ■       ",
            "■  ■■ ■    ■ ■■■■ ■       ",
            "■    ■ ■    ■ ■    ■ ■       ",
            "■■■■  ■■■  ■    ■ ■■■■ "
        };

        static char szLose[5][130] =
        {
            "■        ■■■   ■■■  ■■■■ ",
            "■       ■    ■ ■       ■       ",
            "■       ■    ■  ■■■  ■■■   ",
            "■       ■    ■       ■ ■       ",
            "■■■■  ■■■   ■■■  ■■■■ "
        };

        static char szDraw[5][130] =
        {
            "■■■    ■■■   ■■■  ■      ■ ",
            "■   ■  ■    ■ ■    ■ ■      ■ ",
            "■    ■ ■■■■ ■■■■ ■  ■  ■ ",
            "■   ■  ■   ■  ■    ■ ■ ■■ ■ ",
            "■■■   ■    ■ ■    ■   ■  ■   "
        };

        //勝利判定
        if (playerLine >= RACESIZE_H)
        {
            msleep(2500);
            textbackground(LIGHTGRAY);
            clrscr();
            textcolor(RED);

            stopsound(nMP3Handle);	    // 停止
            closesound(nMP3Handle);	// 停止＆クローズ
            //サウンド
            INT_PTR nMP3Handle;

            char fileMP3[50] = "RaceGoal.mp3";
            nMP3Handle = opensound(fileMP3);    // オープン＆初期化
            if (nMP3Handle == 0)
            {
                printf("Waveファイルの再生準備に失敗しました。\n");
                exit(0);
            }
            playsound(nMP3Handle, 0);	// 再生(1度のみ)
            //引き分けの場合
            if (playerLine == enemyLine)
            {
                for (int a = 1; a < 9; a++)
                {
                    for (int b = 0; b < 5; b++)
                    {
                        gotoxy(a, b + 8);
                        cout << szDraw[b] << endl;
                    }
                    msleep(80);
                }
                break;
            }
            //GOALの文字を表示
            else
            {
                for (int a = 1; a < 9; a++)
                {
                    for (int b = 0; b < 5; b++)
                    {
                        gotoxy(a, b + 8);
                        cout << szGoal[b] << endl;
                    }
                    msleep(80);
                }
                break;
            }
        }
        else if (enemyLine >= RACESIZE_H || pPlayer[0].nLife <= 0)
        {
            msleep(1300);
            textbackground(LIGHTGRAY);
            clrscr();
            textcolor(BLUE);

            stopsound(nMP3Handle);	    // 停止
            closesound(nMP3Handle);	// 停止＆クローズ
            //サウンド
            INT_PTR nMP3Handle;

            char fileMP3[50] = "RaceLose.mp3";
            nMP3Handle = opensound(fileMP3);    // オープン＆初期化
            if (nMP3Handle == 0)
            {
                printf("Waveファイルの再生準備に失敗しました。\n");
                exit(0);
            }
            playsound(nMP3Handle, 0);	// 再生(1度のみ)
            //LOSEの文字を表示
            for (int a = 1; a < 9; a++)
            {
                for (int b = 0; b < 5; b++)
                {
                    gotoxy(a, b + 8);
                    cout << szLose[b] << endl;
                }
                msleep(80);
            }
            break;
        }

        msleep(100);
    }

    rewind(stdin);
    getchar();
}

void SetBackground()
{
    clrscr();
    
    for (int y = 0; y < SCREEN_H; y++)
    {
        for (int x = 0; x < SCREEN_W / 2; x++)
        {//ドット絵表示
            int c = BackgroundDot[y][x];
            textattr(c * 16);
            textcolor(c);
            gotoxy(x * 2 + 1, y + 1);
            printf("  ");
        }
    }
    textcolor(WHITE);
    for (int i = 0; i < 3; i++)
    {
        gotoxy(25, 18 + i);cout << "|";
    }
    gotoxy(2, 2);

}

void Draw(void)
{
    DrawPlayerAll();
}

void PlayerMove()
{
    int nExecLastTime;  //最終実行時間
    int nCurrentTime;   //現在時刻

    //==== 初期化処理 ====
    //システム時刻の取得
    nExecLastTime = nCurrentTime = timeGetTime();

    while (!inport(PK_ESC))
    {
        nCurrentTime = timeGetTime();  //現在時刻の更新

        //--- フレームレートの管理 ---
        if (nCurrentTime - nExecLastTime > FRAMERATE)
        {//待ち時間経過
            nExecLastTime = nCurrentTime;

            //==== 更新処理 ====
            UpdatePlayer();

            //==== 描画処理 =====
            Draw();

        }
    }

    //==== 終了処理 ====
    //EndPlayer();
}
