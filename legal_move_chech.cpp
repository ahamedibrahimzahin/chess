#include<bits/stdc++.h>
#include "chess.h"
using namespace std;


int dr[8]={0, 0, 1, -1, 1, 1, -1, -1};
int dc[8]={1, -1, 0, 0, 1, -1, 1, -1};

void qrb(int r, int c, int player, int st, int en, int moves[][8]){
    
    int side=player?-1:1;

    for (int i = st; i < en; i++)
    {
        for (int j= 1; j <= 8; j++)
        {
            if(r+j*dr[i]> 7 || r+j*dr[i] < 0 || c+j*dc[i] > 7 || c+j*dc[i] < 0)break;
            if(board[r+j*dr[i]][c+j*dc[i]]*side>0)break;
            if(board[r+j*dr[i]][c+j*dc[i]]*side<0){
                moves[r+j*dr[i]][c+j*dc[i]]=-1;
                break;
            }
            moves[r+j*dr[i]][c+j*dc[i]]=1;    
        }
    } 
    return;
}

void queen(int x, int y, int player, int moves[][8]){qrb(x, y, player, 0, 8,  moves);}

void rook(int x, int y, int player, int moves[][8]){qrb(x, y, player, 0, 4,  moves);}

void bishop(int x, int y, int player, int moves[][8]){qrb(x, y, player, 4, 8, moves);}

void king(int r, int c, int player, int moves[][8]){
    int side=player?-1:1;

    for (int i = 0; i < 8; i++)
    {
        if(r+dr[i]> 7 || r+dr[i] < 0 || c+dc[i] > 7 || c+dc[i] < 0)continue;
        if(board[r+dr[i]][c+dc[i]]*side>0)continue;
        if(board[r+dr[i]][c+dc[i]]*side<0){
            moves[r+dr[i]][c+dc[i]]=-1;
            continue;;
        }
        moves[r+dr[i]][c+dc[i]]=1;    
    } 
    return;
    // if(player){
    //     if(long_castle[1] && board[0][1]==0 && board[0][2]==0 && board[0][3]==0)possible_moves[0][3]==1;
    //     if(short_castle[1] && board[0][6]==0 && board[0][5]==0)possible_moves[0][5]==1;
    // }
    // if(player){
    //     if(long_castle[0] && board[7][1]==0 && board[7][2]==0 && board[7][3]==0)possible_moves[7][3]==1;
    //     if(short_castle[0] && board[7][6]==0 && board[7][5]==0)possible_moves[7][5]==1;
    // }
}

void pawn(int r, int c, int player, int moves[][8]){
    int side=player?-1:1;

    if(player){
        if(1==r && board[r-side][c]*side==0 && board[r-side*2][c]*side==0)moves[3][c]=1;
    }
    else if(!player){
        if(r==6 && board[r-side][c]*side==0 && board[r-side*2][c]*side==0)moves[4][c]=1;
    }

    if(board[r-side][c+1]*side<0 && c+1<=7)moves[r-side][c+1]=-1;
    if(board[r-side][c-1]*side<0 && c-1>=0)moves[r-side][c-1]=-1;

    if(board[r-side][c]*side!=0)return;
    moves[r-side][c]=1;
    return;
}

void knight(int r, int c, int player, int moves[][8]){
    int side=player?-1:1;

    for (int i = 4; i < 8; i++)
    {
        if(r+1*dr[i]> 7 || r+1*dr[i] < 0 || c+2*dc[i] > 7 || c+2*dc[i] < 0)continue;
        if(board[r+1*dr[i]][c+2*dc[i]]==0)moves[r+1*dr[i]][c+2*dc[i]]=1;
        if(board[r+1*dr[i]][c+2*dc[i]]*side<0)moves[r+1*dr[i]][c+2*dc[i]]=-1;
    }
    for (int i = 4; i < 8; i++)
    {
        if(r+2*dr[i]> 7 || r+2*dr[i] < 0 || c+1*dc[i] > 7 || c+1*dc[i] < 0)continue;
        if(board[r+2*dr[i]][c+1*dc[i]]==0)moves[r+2*dr[i]][c+1*dc[i]]=1;
        if(board[r+2*dr[i]][c+1*dc[i]]*side<0)moves[r+2*dr[i]][c+1*dc[i]]=-1;
    }
    return;
}


void legal_move_check(int r, int c, int player, int moves[][8]){
    switch (abs(board[r][c]))
    {
    case 1:
        pawn(r, c, player, moves);
        break;
    case 2:
        rook(r, c, player, moves);
        break;
    case 3:
        knight(r, c, player, moves);
        break;
    case 4:
        bishop(r, c, player, moves);
        break;
    case 5:
        queen(r, c, player, moves);
        break;
    case 6:
        king(r, c, player, moves);
        break;   
    }
    return;
}

