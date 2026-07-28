//msg.h
#pragma once

void LoadMsgBMP(int m, const char* filename);

void InitMsg(void);
void UpdateMsg(void);
void DrawMsg(CHAR_INFO* buffer);
void EndMsg(void);