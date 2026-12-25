
#include "raylib.h"
#include "raymath.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    Texture2D texture;
    Rectangle bounds;
} Button;

static bool buttonsEnabled = true;

#define SHADOW_MARGIN 36   

bool ButtonPress(Button b)
{
    bool hover = buttonsEnabled && CheckCollisionPointRec(GetMousePosition(), b.bounds);
    

    Color tint = WHITE;
    if (hover) tint = IsMouseButtonDown(MOUSE_BUTTON_LEFT) ? (Color){ 170, 170, 170, 255 } : (Color){ 210, 210, 210, 255 };
        
    Rectangle source = {0, 0, (float)b.texture.width, (float)b.texture.height};
        
    DrawTexturePro(b.texture, source, b.bounds, (Vector2){0,0},0.0f, tint);
        
    return hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);    
}

bool ChangeSong(Music *music, bool hasMusic, FilePathList songs, int index, bool playing)
{
    if (hasMusic) UnloadMusicStream(*music);
    
    *music = LoadMusicStream(songs.paths[index]);
    if (!IsMusicValid(*music)) return false;
    
    music->looping = false; 
    PlayMusicStream(*music);
    if (!playing) PauseMusicStream(*music);
    return true;
}


Texture2D LoadShadow(const char *path, float scale)
{
    Image image = LoadImage(path);
    int margin = (int)(SHADOW_MARGIN/scale);
    ImageColorTint(&image, BLACK);
    ImageResizeCanvas(&image, image.width + 2*margin, image.height + 2*margin, margin, margin, BLANK);
    ImageBlurGaussian(&image, 2);
    Texture2D shadow = LoadTextureFromImage(image);
    SetTextureFilter(shadow, TEXTURE_FILTER_BILINEAR); 
    UnloadImage(image);
    return shadow;
}

Texture2D LoadSongIcon(const char *path, int size)
{
    Texture2D icon = { 0 };
    int fileSize = 0;
    unsigned char *data = LoadFileData(path, &fileSize);
    if (data == NULL) return icon;
    
    if (fileSize > 10 && memcmp(data, "ID3", 3) == 0 && (data[3] == 3 || data[3] == 4))
    {
        int end = 10 + ((data[6] & 127) << 21 | (data[7] & 127) << 14 | (data[8] & 127) << 7 | (data[9] & 127));
        if (end > fileSize) end = fileSize;
        

        for (int pos = 10; pos + 10 <= end && data[pos] != 0; )
        {
            const unsigned char *frame = data + pos;
            unsigned int length;
            if (data[3] == 4) length = (frame[4] & 127) << 21 | (frame[5] & 127) << 14 | (frame[6] & 127) << 7 | (frame[7] & 127);
            else length = (unsigned int)frame[4] << 24 | frame[5] << 16 | frame[6] << 8 | frame[7];
            
            pos += 10;
            if (length > (unsigned int)(end - pos)) break;
            
            if (memcmp(frame, "APIC", 4) == 0)
            {
                const char *type = NULL;
                unsigned int start = 0;
                for (; start + 4 <= length; start++)
                {
                    if (memcmp(data + pos + start, "\x89PNG", 4) == 0) type = ".png";
                    else if (memcmp(data + pos + start, "\xFF\xD8\xFF", 3) == 0) type = ".jpg";
                    if (type != NULL) break;
                }
                
                Image image = { 0 };
                if (type != NULL) image = LoadImageFromMemory(type, data + pos + start, (int)(length - start));
                if (image.data != NULL)
                {

                    int side = (image.width < image.height) ? image.width : image.height;
                    ImageCrop(&image, (Rectangle){ (image.width - side)/2, (image.height - side)/2, side, side });
                    ImageResize(&image, size, size);
                    icon = LoadTextureFromImage(image);
                    UnloadImage(image);
                }
                break;
            }
            pos += (int)length;
        }
    }
    
    UnloadFileData(data);
    return icon;
}

void DrawScrollingText(Font font, const char *text, Vector2 pos, float fontSize, float maxWidth, double time)
{
    Vector2 size = MeasureTextEx(font, text, fontSize, 0.0f);
    if (size.x <= maxWidth)
    {
        DrawTextEx(font, text, pos, fontSize, 0.0f, WHITE);
        return;
    }
    
    float loop = size.x + 50.0f; 
    float x = pos.x - (float)fmod(time*50.0, loop);
    BeginScissorMode((int)pos.x + SHADOW_MARGIN, (int)pos.y + SHADOW_MARGIN, 
                     (int)maxWidth, (int)size.y + 1);
    DrawTextEx(font, text, (Vector2){ x, pos.y }, fontSize, 0.0f, WHITE);
    DrawTextEx(font, text, (Vector2){ x + loop, pos.y }, fontSize, 0.0f, WHITE);
    EndScissorMode();
}


const char *GetSongName(const char *path)
{
    static char name[512];
    int length = 0;
    for (const char *c = GetFileNameWithoutExt(path); *c != 0 && length < (int)sizeof(name) - 2; c++)
    {
        unsigned char byte = (unsigned char)*c;
        if (byte < 128) name[length++] = byte;
        else
        {
            name[length++] = 0xC0 | (byte >> 6);
            name[length++] = 0x80 | (byte & 63);
        }
    }
    name[length] = 0;
    return name;
}

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_TRANSPARENT | FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_ALWAYS_RUN);
    bool exitWindow = false;
    const float scale = 4.5f;
    const int screenWidth = 112*scale;
    const int screenHeight = 148*scale;
    InitWindow(screenWidth + 2*SHADOW_MARGIN, screenHeight + 2*SHADOW_MARGIN, "CMP3");
 
    const Camera2D camera = { .offset = { SHADOW_MARGIN, SHADOW_MARGIN }, .zoom = 1.0f };
    SetMouseOffset(-SHADOW_MARGIN, -SHADOW_MARGIN);
    ChangeDirectory(GetApplicationDirectory()); 
    SetTargetFPS(144);
    
    Font defont = LoadFontEx("GameCube2001.ttf", 32, NULL, 224);
    Texture2D Background, Bar, BarShadow, Close, Min, Pause, Prev, Skip, Settings, IconBG, Star;
    Background = LoadTexture("Background.png");
    Texture2D Shadow = LoadShadow("Background.png", scale);
    Close = LoadTexture("Close.png");
    Min = LoadTexture("Minimize.png");
    Settings = LoadTexture("Settings.png");
    Bar = LoadTexture("Bar.png");
    BarShadow = LoadTexture("BarShadow.png");
    Prev = LoadTexture("PrevSong.png");
    Pause = LoadTexture("PauseSong.png");
    Skip = LoadTexture("SkipSong.png");
    IconBG = LoadTexture("SongIconBG.png");
    Star = LoadTexture("Star.png");
    
    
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
    
    const char *status = "waiting...";
    char current_song[512] = "No playback";
    
    InitAudioDevice();
    Music music = { 0 };
    bool hasMusic = false;
    bool playing = false;  
    bool started = false;   
    
    FilePathList songs = LoadDirectoryFilesEx("Songs", ".mp3", false);
    int songCount = (int)songs.count;
    int songIndex = 0;
    

    const Vector2 iconBGPos = { screenWidth*0.15f, screenHeight*0.695f };
    const float iconSize = (IconBG.width - 2)*scale;
    Texture2D songIcon = { 0 };
    double songShownAt = 0;
    
    if (songCount > 0)
    {
        hasMusic = ChangeSong(&music, hasMusic, songs, songIndex, playing);
        songIcon = LoadSongIcon(songs.paths[songIndex], (int)iconSize);
        TextCopy(current_song, GetSongName(songs.paths[songIndex]));
        songShownAt = GetTime();
    }

    const Rectangle titleBar = { 0, 0, screenWidth, 28*scale };
    bool dragging = false;
    Vector2 grabPoint = { 0 }; 


    const Rectangle bar = { screenWidth*0.15f, screenHeight*0.870f, Bar.width*scale, Bar.height*scale };
    const Rectangle starSource = { 51, 122, 19, 17 };          
    const Vector2 starCenter = { 9.5f*scale, 9.5f*scale };     
    const float starGrabRadius = 8*scale;
    Vector2 starPos = { bar.x, bar.y + bar.height/2 };
    bool seeking = false;   
    float starGrabX = 0;   

   
    const Rectangle list = { 16*scale, 36*scale, 80*scale, 47*scale };
    const int visibleRows = 8;
    const float rowHeight = list.height/visibleRows;
    const int maxFirstRow = (songCount > visibleRows) ? songCount - visibleRows : 0;
    int firstRow = 0;    
    int hoveredRow = -1;
    double hoveredAt = 0;
    

    const Rectangle volumeBar = { 16*scale, 85*scale, Bar.width*scale, Bar.height*scale };
    const Rectangle volumeGrab = { 14*scale, 83*scale, 84*scale, 8*scale };
    float volume = 1.0f;    
    bool changingVolume = false;

    while (!WindowShouldClose() && !exitWindow) 
    {
        Vector2 mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, titleBar)
            && !CheckCollisionPointRec(mouse, close.bounds)
            && !CheckCollisionPointRec(mouse, min.bounds)
            && !CheckCollisionPointRec(mouse, settings.bounds))
        {
            dragging = true;
            grabPoint = mouse;
        }
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dragging = false;
        if (dragging)
        {

            Vector2 window = GetWindowPosition();
            int moveX = (int)roundf(mouse.x - grabPoint.x);
            int moveY = (int)roundf(mouse.y - grabPoint.y);
            if (moveX != 0 || moveY != 0) SetWindowPosition((int)window.x + moveX, (int)window.y + moveY);
        }
        
        if (hasMusic && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointCircle(mouse, starPos, starGrabRadius))
        {
            seeking = true;
            starGrabX = mouse.x - starPos.x;
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, volumeGrab)) changingVolume = true;
        buttonsEnabled = !seeking && !changingVolume;
        if (changingVolume)
        {
            volume = Clamp((mouse.x - volumeBar.x)/volumeBar.width, 0, 1);
            SetMasterVolume(volume);
            if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) changingVolume = false;
        }
        if (seeking)
        {
            starPos.x = Clamp(mouse.x - starGrabX, bar.x, bar.x + bar.width);
            
            
            if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            {
                float length = GetMusicTimeLength(music);
                float time = (starPos.x - bar.x)/bar.width*length;
                time = Clamp(time, 0, fmaxf(length - 0.1f, 0)); 
                
                PlayMusicStream(music); 
                SeekMusicStream(music, time);
                if (!playing) PauseMusicStream(music);
                seeking = false;
            }
        }
        
        int step = 0;
        int nextSong = -1;
        
        if (hasMusic && playing)
        {
            UpdateMusicStream(music);
            if (!IsMusicStreamPlaying(music) && !seeking) step = 1; 
        }
        
        BeginDrawing();

        ClearBackground(BLANK);
        BeginMode2D(camera);
        
        BeginBlendMode(BLEND_ALPHA_PREMULTIPLY); 
        DrawTextureEx(Shadow, (Vector2){ -SHADOW_MARGIN, -SHADOW_MARGIN + 2*scale }, 0.0f, scale, (Color){ 255, 255, 255, 170 });
        EndBlendMode();
        
        DrawTextureEx(Background, (Vector2){ 0, 0 }, 0.0f, scale, WHITE);
        
        //HEADER BAR
        if(ButtonPress(close)) exitWindow=true;
        if(ButtonPress(min)) MinimizeWindow();
        if(ButtonPress(settings)) MinimizeWindow();
        //PLAYBACK BUTTONS
        if(ButtonPress(prev)) step = -1;
        if(ButtonPress(pause) && hasMusic)
        {
            playing = !playing;
            started = true;
            if (playing) ResumeMusicStream(music);
            else PauseMusicStream(music);
        }
        if(ButtonPress(skip)) step = 1;
        
        //SONG LIST
        bool overList = buttonsEnabled && !dragging && CheckCollisionPointRec(mouse, list);
        if (overList) firstRow -= (int)GetMouseWheelMove();
        firstRow = (int)Clamp(firstRow, 0, maxFirstRow);
        
        int hovered = overList ? firstRow + (int)((mouse.y - list.y)/rowHeight) : -1;
        if (hovered >= songCount) hovered = -1;
        if (hovered != hoveredRow)
        {
            hoveredRow = hovered;
            hoveredAt = GetTime();
        }
        
        for (int i = firstRow; i < songCount && i < firstRow + visibleRows; i++)
        {
            Rectangle row = { list.x, list.y + (i - firstRow)*rowHeight, list.width - 2*scale, rowHeight };
            if (i == songIndex) DrawRectangleRec(row, (Color){ 90, 220, 240, 110 });
            else if (i == hoveredRow) DrawRectangleRec(row, (Color){ 255, 255, 255, 50 });
            
            // Long names scroll while hovered
            double time = (i == hoveredRow) ? GetTime() - hoveredAt : 0;
            DrawScrollingText(defont, GetSongName(songs.paths[i]), (Vector2){ row.x + scale, row.y + 2 }, 24.0f, row.width - 2*scale, time);
        }
        if (maxFirstRow > 0)
        {
            float barHeight = list.height*visibleRows/songCount;
            float barY = list.y + (list.height - barHeight)*firstRow/maxFirstRow;
            DrawRectangleRec((Rectangle){ list.x + list.width - scale, barY, scale, barHeight }, (Color){ 255, 255, 255, 160 });
        }
        if (hoveredRow >= 0 && IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            nextSong = hoveredRow;
            playing = true;
            started = true;
        }
        

        DrawTextureEx(BarShadow, (Vector2){ volumeBar.x - scale, volumeBar.y - scale }, 0.0f, scale, WHITE);
        DrawTextureEx(Bar, (Vector2){ volumeBar.x, volumeBar.y }, 0.0f, scale, (Color){ 70, 100, 130, 255 });
        Rectangle lit = { 0, 0, Bar.width*volume, Bar.height };
        DrawTexturePro(Bar, lit, (Rectangle){ volumeBar.x, volumeBar.y, lit.width*scale, volumeBar.height }, (Vector2){ 0, 0 }, 0.0f, WHITE);
        
        if (step != 0 && songCount > 0) nextSong = (songIndex + step + songCount) % songCount;
        if (nextSong >= 0)
        {
            songIndex = nextSong;
            hasMusic = ChangeSong(&music, hasMusic, songs, songIndex, playing);
            
       
            if (songIndex < firstRow) firstRow = songIndex;
            if (songIndex >= firstRow + visibleRows) firstRow = songIndex - visibleRows + 1;
            
            UnloadTexture(songIcon);
            songIcon = LoadSongIcon(songs.paths[songIndex], (int)iconSize);
            TextCopy(current_song, GetSongName(songs.paths[songIndex]));
            songShownAt = GetTime();
        }
        
        if (!hasMusic || !started) status = "waiting...";
        else status = playing ? "Playing" : "Paused";
    
        DrawTextureEx(BarShadow, (Vector2){ (screenWidth*0.14), screenHeight*0.865}, 0.0f, scale, WHITE);
        DrawTextureEx(Bar, (Vector2){ bar.x, bar.y }, 0.0f, scale, WHITE);
        
        DrawTextureEx(IconBG, iconBGPos, 0.0f, scale, WHITE);
        if (songIcon.id != 0) DrawTextureEx(songIcon, (Vector2){ iconBGPos.x + scale, iconBGPos.y + scale }, 0.0f, iconSize/songIcon.width, WHITE);
        
        DrawTextEx(defont, status, (Vector2){ (float)screenWidth * 0.380f, (float)screenHeight * 0.685f }, 35.0f, 0.0f, WHITE);

        DrawScrollingText(defont, current_song, (Vector2){ screenWidth*0.380f, screenHeight*0.720f }, 37.0f, screenWidth*0.15f + Bar.width*scale - screenWidth*0.380f, GetTime() - songShownAt);
        DrawTextEx(defont, "CMP3", (Vector2){ (float)screenWidth * 0.1925f, (float)screenHeight * 0.072f }, 70.0f, 0.0f, BLACK);
        DrawTextEx(defont, "CMP3", (Vector2){ (float)screenWidth * 0.2f, (float)screenHeight * 0.070f }, 65.0f, 0.0f, WHITE);

        if (!seeking)
        {
            float progress = hasMusic ? GetMusicTimePlayed(music)/GetMusicTimeLength(music) : 0.0f;
            starPos.x = bar.x + bar.width*Clamp(progress, 0, 1);
        }
        float starAngle = -(float)fmod(GetTime()*30.0, 360.0); 
        DrawTexturePro(Star, starSource, (Rectangle){ starPos.x, starPos.y, starSource.width*scale, starSource.height*scale }, starCenter, starAngle, WHITE);

        EndMode2D();
        EndDrawing();
        //----------------------------------------------------------------------------------
    }
   
    if (hasMusic) UnloadMusicStream(music);
    UnloadDirectoryFiles(songs);
    UnloadTexture(songIcon);
    CloseAudioDevice();
    // TODO: Unload all loaded resources at this point
    CloseWindow();  

    return 0;
}
