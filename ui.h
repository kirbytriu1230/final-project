/* ui.h 畫面和音效（Win32 API） */
#ifndef UI_H
#define UI_H

/* 顏色代號 */
#define WHITE  7
#define GREEN  10
#define CYAN   11
#define RED    12
#define YELLOW 14

void uiInit(void);
void setColor(int color);
void clearScreen(void);
void showTitle(void);
void soundRight(void);
void soundWrong(void);
int askExit(void);

#endif
