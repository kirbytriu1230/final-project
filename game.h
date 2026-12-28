/* game.h 猜數字遊戲 */
#ifndef GAME_H
#define GAME_H

int chooseLevel(void);
int playGame(int max, int *tries);
int calcScore(int max, int tries);
void computerDemo(int low, int high, int answer, int step);

#endif
