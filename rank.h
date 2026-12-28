/* rank.h 排行榜和統計 */
#ifndef RANK_H
#define RANK_H

#define MAXREC 100

typedef struct
{
    char name[30];
    int level;
    int tries;
    int score;
} Record;

void saveRecord(const char *name, int level, int tries, int score);
int loadRecords(Record r[]);
void sortRecords(Record r[], int n);
void showRank(void);
void showStats(void);

#endif
