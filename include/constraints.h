#ifndef CONSTRAINTS_H
#define CONSTRAINTS_H
#include "game_state.h"


#include "constraints.h"


extern struct board game[24][26];
int check_for_links_red(int row, int col);


int winner(int player);

int print_adj_to_test();

void init();


int check_for_links_black(int row, int col);
#endif