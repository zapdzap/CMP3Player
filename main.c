
#include "raylib.h"

typedef struct {
    Texture2D texture;
    Rectangle bounds;
} Button;

bool ButtonPress(Button b)
{
    bool hover = CheckCollisionPointRec(GetMousePosition(), b.bounds);
    
    int frame = 0;
    if (hover) frame = IsMouseButtonDown(MOUSE_BUTTON_LEFT) ? 2 : 1;
        
    float frameWidth = b.texture.width;
    Rectangle source = {frame * frameWidth, 0, frameWidth, (float)b.texture.height};
        
    DrawTexturePro(b.texture, source, b.bounds, (Vector2){0,0},0.0f, WHITE);
        
    return hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);    
}

int main(void)
{
  //SetConfigFlags(FLAG_WINDOW_TRANSPARENT | FLAG_WINDOW_UNDECORATED);
    bool exitWindow = false;
    const float scale = 3.0f;
    const int screenWidth = 112*scale;
    const int screenHeight = 148*scale;
    InitWindow(screenWidth, screenHeight, "CMP3Player");
    SetTargetFPS(144);

    Texture2D Background, Bar, BarShadow, Close, Min, Pause, Prev, Skip, Settings, IconBG, Star;
    Background = LoadTexture("Background.png");
    Close = LoadTexture("Close.png");
    //Min = LoadTexture("Minimize.png");
    //Settings = LoadTexture("Settings.png");
    //Bar = LoadTexture("Bar.png");
    //BarShadow = LoadTexture("BarShadow.png");
    
    Button close = {
        .texture = Close,
        .bounds = {screenWidth*0.75f, screenHeight*0.085f, Close.width*scale, Close.height*scale}
    };


    while (!WindowShouldClose() && !exitWindow) 
    {

        BeginDrawing();

        ClearBackground(BLANK);
        DrawTextureEx(Background, (Vector2){ 0, 0 }, 0.0f, scale, WHITE);
        
        if(ButtonPress(close)) exitWindow=true;
        if(ButtonPress(close)) exitWindow=true;
        
        
        
            //DrawTextureEx(Close, (Vector2){ screenWidth*0.75, screenHeight*0.085}, 0.0f, scale, WHITE);
            //DrawTextureEx(Min, (Vector2){ screenWidth*0.63, screenHeight*0.085}, 0.0f, scale, WHITE);
            //DrawTextureEx(Settings, (Vector2){ screenWidth*0.51, screenHeight*0.085}, 0.0f, scale, WHITE);
            //DrawTextureEx(BarShadow, (Vector2){ (screenWidth*0.14), screenHeight*0.865}, 0.0f, scale, WHITE);
            //DrawTextureEx(Bar, (Vector2){ (screenWidth*0.15), screenHeight*0.870}, 0.0f, scale, WHITE);
            

            

        EndDrawing();
        //----------------------------------------------------------------------------------
    }


    // TODO: Unload all loaded resources at this point

    CloseWindow();  

    return 0;
}
