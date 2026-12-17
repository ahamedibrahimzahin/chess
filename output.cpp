    #include<bits/stdc++.h>
    #include "chess.h"
    #include "raylib.h"

    static Texture2D pieces[13];
    static Texture2D boardtexture; 
    static Texture2D move_hints[4];
    static Texture2D aiMove;
    void load_assets(){
        
        boardtexture = LoadTexture("png/board.png");
        pieces[5] = LoadTexture("png/p.png");
        pieces[4] = LoadTexture("png/r.png");
        pieces[3] = LoadTexture("png/h.png");
        pieces[2] = LoadTexture("png/b.png");
        pieces[1] = LoadTexture("png/q.png");
        pieces[0] = LoadTexture("png/k.png");
        pieces[7] = LoadTexture("png/wp.png");
        pieces[8] = LoadTexture("png/wr.png");
        pieces[9] = LoadTexture("png/wh.png");
        pieces[10] = LoadTexture("png/wb.png");
        pieces[11] = LoadTexture("png/wq.png");
        pieces[12] = LoadTexture("png/wk.png");
        //move_hints[2]=LoadTexture("png/chosen_piece.png");
        move_hints[2]=LoadTexture("png/legal_moves.png");
        move_hints[0]=LoadTexture("png/redsqauare.png");
        aiMove=LoadTexture("png/chosen_piece.png");
    }

    void output(){
        BeginDrawing();
                ClearBackground(WHITE);
                DrawTextureEx(boardtexture, {0, 0}, 0, 25, WHITE);
                for (int i = 0; i < 8; i++)
                {
                    for (int j = 0; j < 8; j++)
                    {
                        if((j==AImoved[0] && i==AImoved[1]) || (j==AImoved[2] && i==AImoved[3]))
                        DrawTextureEx(aiMove, {(float)(i*100), (float)(j*100)}, 0.0, (25.0/8.0), Fade(WHITE, 0.5f));
                        
                        if(possible_moves[j][i]==0)goto skip;
                        DrawTextureEx(move_hints[possible_moves[j][i]+1], {(float)(i*100), (float)(j*100)}, 0, (25.0/8.0), WHITE);
                        skip:

                        if(board[j][i]==0)continue;
                        DrawTextureEx(pieces[board[j][i]+6], {(float)(i*100+8), (float)(j*100-5)}, 0, 3.0, WHITE);
                    }   
                }
            EndDrawing();
    }