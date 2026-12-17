#include<bits/stdc++.h>
using namespace std;
#include "raylib.h"
#include "chess.h"
//int logic=0;
int turn=0;
int choose_piece_or_place=0;
int is_right_piece_clicked=0; 
int AImoved[4]={0, 0, 0, 0};
int total_pieces=0;

int choose_x, choose_y;
int place_x, place_y;

// bool long_castle[]={true, true};
// bool short_castle[]={true, true};

typedef struct 
{
    int best_eval;
    int from;
    int to;
}best_eval_move;


void swap(int r1, int c1, int r2, int c2){
    board[r2][c2]=board[r1][c1];
    board[r1][c1]=0;
    return;
}


void reset_possible_moves(){
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            possible_moves[i][j]=0;
        }
        
    }
    
}
//ALL HAIL THE MIGHTY MINIMAX!!!

best_eval_move minimax(int depth, int player, int alpha, int beta){
    int idk=evaluation();
    if(depth==0) return {idk, -1, -1};
    if(abs(idk)>50000) return{idk, -1, -1};

    if(!player){
        int maxeval=INT_MIN;
        int bi=-1, bj=-1;
        for (int i = 0; i < 64; i++)
        {
            int frow=i/8, fcol=i%8;
            if(board[frow][fcol]<=0)continue;

            int search_position[8][8]={};
            legal_move_check(frow, fcol, player, search_position);
            for (int j = 0; j < 64; j++)
            {
                
                int trow=j/8, tcol=j%8;
                if(search_position[trow][tcol]==0)continue;

                int captured=0;
                if(search_position[trow][tcol]==-1){
                    captured=board[trow][tcol];
                }

                swap(frow, fcol, trow, tcol);
                int eval=minimax(depth-1,1, alpha, beta).best_eval;
                swap(trow, tcol, frow, fcol);
                board[trow][tcol]=captured;
                
                if(eval>maxeval){
                    maxeval=eval;
                    bi=i;
                    bj=j;
                }
                if(alpha<eval)alpha=eval;
                if(beta<=alpha)goto skip;
            }
            
        }
        skip:
        if(bi==-1)return{idk, -1, -1};
        return {maxeval, bi, bj};

    }
    else{
        int mineval=INT_MAX;
        int bi=-1, bj=-1;
        for (int i = 0; i < 64; i++)
        {
            int frow=i/8, fcol=i%8;
            if(board[frow][fcol]>=0)continue;

            int search_position[8][8]={};
            legal_move_check(frow, fcol, player, search_position);
            for (int j = 0; j < 64; j++)
            {
                
                int trow=j/8, tcol=j%8;
                if(search_position[trow][tcol]==0)continue;

                int captured=0;
                if(search_position[trow][tcol]==-1){
                    captured=board[trow][tcol];
                }

                swap(frow, fcol, trow, tcol);
                int eval=minimax(depth-1,0, alpha, beta).best_eval;
                swap(trow, tcol, frow, fcol);
                board[trow][tcol]=captured;
                
                if(eval<mineval){
                    mineval=eval;
                    bi=i;
                    bj=j;
                }
                if(beta>eval)beta=eval;
                if(beta<=alpha)goto skip2;
            }
            
        }
        skip2:
        if(bi==-1)return{idk, -1, -1};
        return {mineval, bi, bj};
    }
    
}



void logic(){

    total_pieces=0;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if(board[i][j]!=0)total_pieces++;
        }
    }
    
    if(turn==0){
        if(in.clicked==0)return;
        int x=evaluation();
        cout << total_pieces << ' ' << x << '\n';
        if(choose_piece_or_place==0){
            choose_x=in.x;
            choose_y=in.y;
            if(board[choose_y][choose_x]<=0){
                cout << "You chose a wrong piece. Try again!\n";
                return;
            }
            choose_piece_or_place=1;
            legal_move_check(choose_y, choose_x, 0, possible_moves);
        }
        else{
            place_x=in.x;
            place_y=in.y;
            if(board[choose_y][choose_x]==board[place_y][place_x]){
                reset_possible_moves();
                choose_piece_or_place=0;
                return;
            }
            if(possible_moves[place_y][place_x]==0){
                cout << "You chose a wrong square. Try again!\n";
                return;
            }
            choose_piece_or_place=0;
            swap(choose_y, choose_x, place_y, place_x);
            turn=1;
            reset_possible_moves();
        }
        goto idk;
    }

    if(turn==1){
        // if(in.clicked==0)return;
        // if(choose_piece_or_place==0){
        //     choose_x=in.x;
        //     choose_y=in.y;
        //     if(board[choose_y][choose_x]>=0){
        //         cout << "You chose a wrong piece. Try again!\n";
        //         return;
        //     }
        //     choose_piece_or_place=1;
        //     legal_move_check(choose_y, choose_x, 1);
        // }
        // else{
        //     place_x=in.x;
        //     place_y=in.y;
        //     if(board[choose_y][choose_x]==board[place_y][place_x]){
        //         reset_possible_moves();
        //         choose_piece_or_place=0;
        //         return;
        //     }
        //     if(possible_moves[place_y][place_x]==0){
        //         cout << "You chose a wrong square. Try again!\n";
        //         return;
        //     }
        //     choose_piece_or_place=0;
        //     swap();
        //     turn=0;
        //     reset_possible_moves();
        // }
        best_eval_move yippeee=minimax(6, 1, INT_MIN, INT_MAX);
        swap(yippeee.from/8, yippeee.from%8, yippeee.to/8, yippeee.to%8);
        AImoved[0]=yippeee.from/8;
        AImoved[1]=yippeee.from%8;
        AImoved[2]=yippeee.to/8;
        AImoved[3]=yippeee.to%8;
        turn=0;

    }
    idk:
    // if(board[0][0]!=-2 || board[0][4]!=-6)long_castle[1]=false;
    // if(board[0][7]!=-2 || board[0][4]!=-6)long_castle[1]=false;
    // if(board[7][0]!=2 || board[7][4]!=6)long_castle[1]=false;
    // if(board[7][7]!=2 || board[7][4]!=6)long_castle[1]=false;
    
    for (int i = 0; i < 8; i++)
    {
        if(board[7][i]==-1)board[7][i]=-5;
        if(board[0][i]==1)board[0][i]=5;
    }
}