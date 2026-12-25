
#include "raylib.h"
#include <stddef.h>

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
    SetConfigFlags(FLAG_WINDOW_TRANSPARENT | FLAG_WINDOW_UNDECORATED);
    bool exitWindow = false;
    const float scale = 4.5f;
    const int screenWidth = 112*scale;
    const int screenHeight = 148*scale;
    InitWindow(screenWidth, screenHeight, "CMP3Player");
    SetTargetFPS(144);
    
    Font defont = LoadFont("GameCube2001.ttf");
    Texture2D Background, Bar, BarShadow, Close, Min, Pause, Prev, Skip, Settings, IconBG, Star;
    Background = LoadTexture("Background.png");
    Close = LoadTexture("Close.png");
    Min = LoadTexture("Minimize.png");
    Settings = LoadTexture("Settings.png");
    Bar = LoadTexture("Bar.png");
    BarShadow = LoadTexture("BarShadow.png");
    Prev = LoadTexture("PrevSong.png");
    Pause = LoadTexture("PauseSong.png");
    Skip = LoadTexture("SkipSong.png");
    IconBG = LoadTexture("SongIconBG.png");
    
    
    Button close = {
        .texture = Close,
        .bounds = {screenWidth*0.75f, screenHeight*0.085f, Close.width*scale, Close.height*scale}
    };
    
    Button min = {
        .texture = Min,
        .bounds = {screenWidth*0.63f, screenHeight*0.085f, Min.width*scale, Min.height*scale}
    };
    
    Button settings = {
        .texture = Settings,
        .bounds = {screenWidth*0.51f, screenHeight*0.085f, Min.width*scale, Min.height*scale}
    };
    
    Button prev = {
        .texture = Prev,
        .bounds = {screenWidth*0.375f, screenHeight*0.780f, Prev.width*scale, Prev.height*scale}
    };
    
    Button pause = {
        .texture = Pause,
        .bounds = {screenWidth*0.5425f, screenHeight*0.780f, Pause.width*scale, Pause.height*scale}
    };
    
    Button skip = {
        .texture = Skip,
        .bounds = {screenWidth*0.715f, screenHeight*0.780f, Skip.width*scale, Skip.height*scale}
    };
    
    char status[] = "waiting...";
    char current_song[] = "No playback";
    

    while (!WindowShouldClose() && !exitWindow) 
    {

        BeginDrawing();

        ClearBackground(BLANK);
        DrawTextureEx(Background, (Vector2){ 0, 0 }, 0.0f, scale, WHITE);
        
        //HEADER BAR
        if(ButtonPress(close)) exitWindow=true;
        if(ButtonPress(min)) MinimizeWindow();
        if(ButtonPress(settings)) MinimizeWindow();
        //PLAYBACK BUTTONS
        if(ButtonPress(prev)) MinimizeWindow();
        if(ButtonPress(pause)) MinimizeWindow();
        if(ButtonPress(skip)) MinimizeWindow();
    
        DrawTextureEx(BarShadow, (Vector2){ (screenWidth*0.14), screenHeight*0.865}, 0.0f, scale, WHITE);
        DrawTextureEx(Bar, (Vector2){ (screenWidth*0.15), screenHeight*0.870}, 0.0f, scale, WHITE);
        
        DrawTextureEx(IconBG, (Vector2){ (screenWidth*0.15), screenHeight*0.695}, 0.0f, scale, WHITE);
        
        DrawTextEx(defont, status, (Vector2){ (float)screenWidth * 0.380f, (float)screenHeight * 0.685f }, 35.0f, 0.0f, WHITE);
        DrawTextEx(defont, current_song, (Vector2){ (float)screenWidth * 0.380f, (float)screenHeight * 0.720f }, 37.0f, 0.0f, WHITE);
        DrawTextEx(defont, "CMP3", (Vector2){ (float)screenWidth * 0.1925f, (float)screenHeight * 0.072f }, 70.0f, 0.0f, BLACK);
        DrawTextEx(defont, "CMP3", (Vector2){ (float)screenWidth * 0.2f, (float)screenHeight * 0.070f }, 65.0f, 0.0f, WHITE);

            

        EndDrawing();
        //----------------------------------------------------------------------------------
    }


    // TODO: Unload all loaded resources at this point

    CloseWindow();  

    return 0;
}
