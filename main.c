/* main.c 終極密碼大挑戰 主程式 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ui.h"
#include "game.h"
#include "rank.h"

void showMenu(void);
void startGame(void);
void showHelp(void);
void demo(void);

int main(void)
{
    int choice;

    uiInit();
    srand((unsigned)time(NULL));

    while (1)
    {
        showMenu();
        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin))
                return 0;
            while (getchar() != '\n')
                ;
            continue;
        }

        switch (choice)
        {
        case 1:
            startGame();
            break;
        case 2:
            showRank();
            break;
        case 3:
            showStats();
            break;
        case 4:
            demo();
            break;
        case 5:
            showHelp();
            break;
        case 0:
            if (askExit())
            {
                printf("掰掰！\n");
                return 0;
            }
            break;
        default:
            printf("沒有這個選項！\n");
        }
        system("pause");
    }
    return 0;
}

void showMenu(void)
{
    clearScreen();
    showTitle();
    printf("1. 開始遊戲\n");
    printf("2. 排行榜\n");
    printf("3. 成績統計\n");
    printf("4. 電腦示範\n");
    printf("5. 遊戲說明\n");
    printf("0. 離開\n");
    printf("> ");
}

void startGame(void)
{
    char name[30];
    int max, tries, score;

    printf("\n請輸入你的名字（英文，不要空白）：");
    scanf("%29s", name);

    max = chooseLevel();
    playGame(max, &tries);

    score = calcScore(max, tries);
    printf("你的分數：%d 分\n", score);

    saveRecord(name, max, tries, score);
}

void showHelp(void)
{
    printf("\n電腦會想一個數字，你要把它猜出來。\n");
    printf("每猜一次，電腦會說太大還是太小，範圍會越來越小。\n");
    printf("猜的次數越少，分數越高，最高 100 分。\n");
}

void demo(void)
{
    int max = 100;
    int answer = rand() % max + 1;

    printf("\n電腦想的數字是 %d，看電腦怎麼用二分法猜：\n", answer);
    computerDemo(1, max, answer, 1);
}
