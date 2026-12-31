/* rank.c 排行榜和統計 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include "rank.h"
#include "ui.h"

#define FILENAME "rank.txt"

/* 把一筆成績加到檔案最後面 */
void saveRecord(const char *name, int level, int tries, int score)
{
    FILE *fp = fopen(FILENAME, "a");

    if (fp == NULL)
    {
        printf("存檔失敗！\n");
        return;
    }
    fprintf(fp, "%s %d %d %d\n", name, level, tries, score);
    fclose(fp);
}

/* 從檔案讀出全部成績，回傳筆數 */
int loadRecords(Record r[])
{
    FILE *fp = fopen(FILENAME, "r");
    int n = 0;

    if (fp == NULL)
        return 0;

    while (n < MAXREC &&
        fscanf(fp, "%s %d %d %d", r[n].name, &r[n].level,
            &r[n].tries, &r[n].score) == 4)
    {
        n++;
    }
    fclose(fp);
    return n;
}

/* 交換兩筆成績 */
static void swapRecord(Record *a, Record *b)
{
    Record t = *a;
    *a = *b;
    *b = t;
}

/* 氣泡排序，分數高的排前面 */
void sortRecords(Record r[], int n)
{
    int i, j;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (r[j].score < r[j + 1].score)
                swapRecord(&r[j], &r[j + 1]);
        }
    }
}

/* 顯示前 10 名 */
void showRank(void)
{
    Record r[MAXREC];
    int n = loadRecords(r);
    int i;

    if (n == 0)
    {
        printf("\n還沒有任何紀錄喔！\n");
        return;
    }

    sortRecords(r, n);

    setColor(CYAN);
    printf("\n名次  名字            範圍  次數  分數\n");
    setColor(WHITE);
    for (i = 0; i < n && i < 10; i++)
    {
        if (i == 0)
            setColor(YELLOW);
        printf("%3d   %-15s %4d  %4d  %4d\n", i + 1, r[i].name,
            r[i].level, r[i].tries, r[i].score);
        setColor(WHITE);
    }
}

/* 統計：平均分數和標準差 */
void showStats(void)
{
    Record r[MAXREC];
    int n = loadRecords(r);
    int i;
    double sum = 0, avg, var = 0;

    if (n == 0)
    {
        printf("\n還沒有任何紀錄喔！\n");
        return;
    }

    for (i = 0; i < n; i++)
        sum += r[i].score;
    avg = sum / n;

    for (i = 0; i < n; i++)
        var += pow(r[i].score - avg, 2);
    var = var / n;

    printf("\n總共玩了 %d 場\n", n);
    printf("平均分數：%.2f\n", avg);
    printf("標準差：%.2f\n", sqrt(var));
}
