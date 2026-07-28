//key.h
#pragma once

//==== ƒOƒ[ƒoƒ‹•Ï” ====
extern bool key1;
extern bool key2;
extern bool getkey1;
extern bool getkey2;

void LoadKeyBMP(int m, const char* filename);

void InitKey(void);
void UpdateKey(void);
void DrawKey(CHAR_INFO* buffer);
void EndKey(void);