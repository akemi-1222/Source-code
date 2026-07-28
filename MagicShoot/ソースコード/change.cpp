// change.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>
#include "change.h"
#include "main.h"
#include "player.h"

void InitChange(void)
{
	ShowChange = false;
}

void UpdateChange(void)
{
	
}

void DrawChange(void)
{
    if (!ShowChange) return;

    textattr(4);
    for (int y = 0; y < SCREEN_H; y++)
    {
        for (int x = 0; x < SCREEN_W / 2; x++)
        {
            gotoxy(x * 2 + 1, y + 1);
            printf("  ");

        }
        msleep(10);
    }

    ShowChange = false;

    //優先順位：ステージ → マップ
    if (stage1)      SetMode(MODE_GAME);
    else if (stage2) SetMode(MODE_GAME2);
    else if (map)    SetMode(MODE_MAP);

    //切替後にフラグを必ず落とす（次の切替の邪魔をしない）
    stage1 = false;
    stage2 = false;
    map = false;
}

void EndChange(void)
{

}