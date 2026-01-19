#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "constraints.h"

#include "game_state.h"


typedef enum {
    EMPTY = 0,
    RED_UNLINKED = 1,
    BLACK_UNLINKED = 2,
    RED_LINKED = 3,
    BLACK_LINKED = 4,
    FORBIDDEN  =5,
    WALL_left_right = 6
} pieces;


struct board{
    int player;
    pieces state;
};


int make_move(int x, int y, int player);

void initialise();

void display_board();

#endif
