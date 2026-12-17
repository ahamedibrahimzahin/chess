#pragma once

void load_assets();
void output();
void logic();
void input();

extern int board[8][8];
extern int idky[8][8];
extern int possible_moves[8][8];
extern int AImoved[4];

extern bool long_castle[2];
extern bool short_castle[2];
extern int total_pieces;


typedef struct inp{
    int x=0, y=0; 
    int clicked=0;
    int restart;
}inp;

extern inp in;


void legal_move_check(int x, int y, int player, int moves[][8]);
int evaluation();
