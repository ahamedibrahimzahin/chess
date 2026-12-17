#include "chess.h"
#include <bits/stdc++.h>
#include "raylib.h"
using namespace std;
struct inp in;

int x, y;
void input(){
    in.clicked=0;
    in.restart=IsKeyPressed(KEY_X);    
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        in.x=GetMouseX()/100;
        in.y=GetMouseY()/100;
        in.clicked=1;
        cout << in.x << ' ' << in.y << '\n';
    }
    return;
}

