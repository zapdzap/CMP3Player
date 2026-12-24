#include "raylib.h"








int main()
{
   
    InitWindow(600,850,"basic window");
    SetTargetFPS(144);
    
    while(!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(RAYWHITE);
        EndDrawing();
    }
    
    CloseWindow();
    
}