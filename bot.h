#ifndef BOT_H
#define BOT_H

#include "game.h"

/*chooses a valid move for the bot and stores it in the four pointers. */
void bot_choose_move(const Game *g , int *r1, int *c1, int *r2, int *c2);

#endif

