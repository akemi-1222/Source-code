//msg.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>
#include "msg.h"
#include "main.h"
#include "player.h"
#include "stage1.h"
#include "stage2.h"
#include "key.h"
#include "treasure.h"


//==== 定義・マクロ定義 ====
#define SIZE_X (50)
#define SIZE_Y (34)

//BMP → 数字ドット変換用
unsigned char MsgDot[4][SIZE_Y][SIZE_X];

//==== BMP読み込み（Windows API）====
void LoadMsgBMP(int m,const char* filename)
{
    HBITMAP hBmp = (HBITMAP)LoadImageA(
        NULL,
        filename,
        IMAGE_BITMAP,
        0, 0,
        LR_LOADFROMFILE
    );
    if (!hBmp) return;

    HDC memdc = CreateCompatibleDC(NULL);
    SelectObject(memdc, hBmp);

    for (int y = 0; y < SIZE_Y; y++)
    {
        for (int x = 0; x < SIZE_X; x++)
        {
            COLORREF col = GetPixel(memdc, x, y);
            MsgDot[m][y][x] = ColorToIndex(col);
        }
    }
}

void InitMsg(void)
{
    // ShowMsg 用（slot 0）
    LoadMsgBMP(0, "msg2.bmp"); // 初期表示
    // ShowMsg2 用（slot 1）
    LoadMsgBMP(1, "msg4.bmp"); // 初期表示
    // ShowMsg3 用（slot 2）
    LoadMsgBMP(2, "msg7.bmp"); // 初期表示
    // ShowMsg4 用（slot 3）
    LoadMsgBMP(3, "msg6.bmp"); // 初期表示
}

void UpdateMsg(void)
{
    int dirX = inport(PJ1_XPOS);

    bool stickR = false, stickL = false;
    if (dirX != -1)
    {
        if (dirX > CONTROLLER_CENTER + DEADZONE) stickR = true;
        if (dirX < CONTROLLER_CENTER - DEADZONE) stickL = true;
    }

    bool nowm = (stickR || stickL || inport(PK_LEFT) || inport(PK_RIGHT));
    bool nowc = (inport(PK_X) || (inport(PJ1_BTNS) == 2));

    static bool oldm = false;
    static bool oldc = false;

    // ShowMsg用
    static bool toggle1 = false;      // false=msg2, true=msg1
    static bool prevShow1 = false;

    if (ShowMsg && !prevShow1) { oldm = nowm; oldc = nowc; }
    prevShow1 = ShowMsg;

    if (ShowMsg)
    {
        
        if (nowm && !oldm)
        {
            
            toggle1 = !toggle1;
            LoadMsgBMP(0, toggle1 ? "msg1.bmp" : "msg2.bmp");
        }
        if (nowc && !oldc)
        {
            StopBGM();
            StartSelectBGM();
            stage1 = true;
            stage2 = false;
            canScroll = true;
            ShowMsg = false;
            ShowChange = false;

            if (!toggle1) ShowChange = true; // あなたの元ロジック維持
        }
    }

    // ShowMsg2用
    static bool toggle2 = false;      // false=msg4, true=msg3
    static bool prevShow2 = false;

    if (ShowMsg2 && !prevShow2) { oldm = nowm; oldc = nowc; }
    prevShow2 = ShowMsg2;

    if (ShowMsg2)
    {
        
        if (nowm && !oldm)
        {
            toggle2 = !toggle2;
            LoadMsgBMP(1, toggle2 ? "msg3.bmp" : "msg4.bmp");
        }
        if (nowc && !oldc)
        {
            StopBGM();
            StartSelectBGM();
            stage2 = true;
            stage1 = false;
            canScroll = true;
            ShowMsg2 = false;
            ShowChange = false;
            if (!toggle2) ShowChange = true;
        }
    }


    // ShowMsg3用
    static bool toggle3 = false;      // false=msg6, true=msg5
    static bool prevShow3 = false;

    if (ShowMsg3 && !prevShow3) { oldm = nowm; oldc = nowc; }
    prevShow3 = ShowMsg3;

    if (ShowMsg3)
    {
        /*getkey1 = true;
        getkey2 = true;*/

        /*if (nowm && !oldm)
        {
            toggle3 = !toggle3;
            LoadMsgBMP(2, toggle3 ? "msg5.bmp" : "msg6.bmp");
        }*/
        if (nowc && !oldc)
        {
            StopBGM();
            StartSelectBGM();
            stage1 = false;
            stage2 = false;
            ShowMsg3 = false;
            ShowChange = false;
            //if (!toggle3) ShowChange = true;
        }
        
    }

    // ShowMsg4用
    static bool toggle4 = false;      // false=msg6, true=msg5
    static bool prevShow4 = false;

    if (ShowMsg4 && !prevShow4) { oldm = nowm; oldc = nowc; }
    prevShow4 = ShowMsg4;

    if (ShowMsg4)
    {
        if (nowm && !oldm)
        {
            toggle4 = !toggle4;
            LoadMsgBMP(3, toggle4 ? "msg5.bmp" : "msg6.bmp");
        }
        if (nowc && !oldc)
        {
            StopBGM();
            StartSelectBGM();
            stage1 = false;
            stage2 = false;
            ShowMsg4 = false;
            ShowChange = false;
            open = false;
            if (!toggle4) open = true;
        }

    }

    oldm = nowm;
    oldc = nowc;
}

void DrawMsg(CHAR_INFO* buffer)
{
    int baseX = 65;
    int baseY = 17;

    int m = 0;
    if (ShowMsg2) m = 1;
    if (ShowMsg3) m = 2;
    if (ShowMsg4) m = 3;

    for (int y = 0; y < SIZE_Y; y++)
    {
        for (int x = 0; x < SIZE_X; x++)
        {
            unsigned char c = MsgDot[m][y][x];
            if (c == 0) continue;

            int sx = baseX + x * 2;   //横を2倍
            int sy = baseY + y;

            int index1 = sy * SCREEN_W + sx;
            int index2 = sy * SCREEN_W + (sx + 1);

            buffer[index1].Char.AsciiChar = ' ';
            buffer[index1].Attributes = c << 4;

            buffer[index2].Char.AsciiChar = ' ';
            buffer[index2].Attributes = c << 4;
        }
    }
}

void EndMsg(void) 
{

}