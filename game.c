/* game.c 猜數字遊戲 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "game.h"
#include "ui.h"

/* 選難度，回傳數字的最大值 */
int chooseLevel(void)
{
    int c;

    do
    {
        printf("\n請選擇難度：\n");
        printf("1. 簡單 (1~50)\n");
        printf("2. 普通 (1~100)\n");
        printf("3. 困難 (1~1000)\n");
        printf("> ");
        scanf("%d", &c);
    } while (c < 1 || c > 3);

    switch (c)
    {
    case 1:
        return 50;
    case 2:
        return 100;
    default:
        return 1000;
    }
}

/* 開始猜，tries 用指標把猜的次數傳回去，回傳答案 */
int playGame(int max, int *tries)
{
    int answer = rand() % max + 1;
    int low = 1;
    int high = max;
    int guess;

    *tries = 0;

    do
    {
        printf("\n請猜 %d ~ %d 之間的數字：", low, high);
        scanf("%d", &guess);

        if (guess < low || guess > high)
        {
            setColor(RED);
            printf("超出範圍了！\n");
            setColor(WHITE);
            continue;
        }

        (*tries)++;

        if (guess < answer)
        {
            low = guess + 1;
            setColor(YELLOW);
            printf("太小了！\n");
            setColor(WHITE);
            soundWrong();
        }
        else if (guess > answer)
        {
            high = guess - 1;
            setColor(YELLOW);
            printf("太大了！\n");
            setColor(WHITE);
            soundWrong();
        }
    } while (guess != answer);

    setColor(GREEN);
    printf("\n答對了！答案是 %d，你猜了 %d 次\n", answer, *tries);
    setColor(WHITE);
    soundRight();

    return answer;
}

/* 算分數：用 log2 算出最少要猜幾次，猜越少分數越高 */
int calcScore(int max, int tries)
{
    int best = (int)ceil(log2(max));
    int score = (int)(100.0 * best / tries);

    if (score > 100)
        score = 100;
    return score;
}

/* 電腦示範：用遞迴的二分搜尋，每次猜中間 */
void computerDemo(int low, int high, int answer, int step)
{
    int mid = (low + high) / 2;

    printf("第 %d 次：電腦猜 %d", step, mid);

    if (mid == answer)
    {
        setColor(GREEN);
        printf("  -> 猜中了！\n");
        setColor(WHITE);
        return;
    }
    if (mid < answer)
    {
        printf("  -> 太小\n");
        computerDemo(mid + 1, high, answer, step + 1);
    }
    else
    {
        printf("  -> 太大\n");
        computerDemo(low, mid - 1, answer, step + 1);
    }
}
