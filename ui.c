/* ui.c 畫面（Win32 API） */
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "ui.h"

/* 讓終端機可以顯示中文 */
void uiInit(void)
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    SetConsoleTitleA("Guess Password");
    setvbuf(stdout, NULL, _IONBF, 0);
}

/* 改變文字顏色 */
void setColor(int color)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, color);
}

void clearScreen(void)
{
    system("cls");
}

void showTitle(void)
{
    setColor(CYAN);
    printf("==============================\n");
    printf("            猜密碼\n");
    printf("==============================\n");
    setColor(WHITE);
}

/* 跳出視窗問要不要離開，按「是」回傳 1 */
int askExit(void)
{
    int r = MessageBoxW(NULL, L"確定要離開遊戲嗎？", L"猜密碼",
        MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2);
    return r == IDYES;
}
