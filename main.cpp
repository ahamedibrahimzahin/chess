#include "raylib.h"
#include "chess.h"
#include <bits/stdc++.h>
using namespace std;


int main(){
    InitWindow(800, 800, "zahin's chess\n");
    load_assets();
    SetTargetFPS(5);
    
    while (!WindowShouldClose())
    {
        input();
        logic();
        output();
    }
    
    CloseWindow();
    return 0;
}
