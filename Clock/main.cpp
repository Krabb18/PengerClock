#include <iostream>
#include <chrono>
#include <ctime>

#include <string>
#include <raylib.h>

using namespace std;

struct TimeStruct
{
    int firstLetter;
    int secondLetter;
};

TimeStruct timeStructs[3];

void SetTimeStruct(string timeStr, int index)
{
    if(timeStr.size() == 2)
    {
        string f = "";
        f+= timeStr[0];
        timeStructs[index].firstLetter = stoi(f);

        f = "";
        f+= timeStr[1];
        timeStructs[index].secondLetter = stoi(f);
    }
    else if(timeStr.size() == 1)
    {
        string f = "";
        f+= timeStr[0];
        timeStructs[index].firstLetter = 0;
        timeStructs[index].secondLetter = stoi(f);
    }
}

int main()
{
    //cout << "Done" << endl;

    InitWindow(1280, 800, "PenguClock");
    InitAudioDevice();

    Music ringTone = LoadMusicStream("STOMP.ogg");

    int x = 0;
    int y = 0;
    int animFrames = 0;

    Texture2D numTex = LoadTexture("digits.png");
    Texture2D penger = LoadTexture("Penger.png");
    Image pengerGif = LoadImageAnim("Rocket.gif", &animFrames);
    Texture2D pengerGifTex = LoadTextureFromImage(pengerGif);

    Rectangle sourceRect = {150.0f*x, 0.0f, 150.0f, 180.0f};
    Rectangle destRect = {100.0f, 200.0f, 200.0f, 200.0f};

    bool ring = false;

    int frameCounter = 0;
    int delay = 30;
    int curFrame = 0;
    int nextFrameDataOffset = 0;

    while (!WindowShouldClose())
    {
        //Musics
        UpdateMusicStream(ringTone);

        //Update the time structs
        auto time = chrono::system_clock::now();
        time_t time_c = chrono::system_clock::to_time_t(time);
        tm* local_time = std::localtime(&time_c);

        string hourStr = to_string(local_time->tm_hour);
        string minStr = to_string(local_time->tm_min);
        string secStr = to_string(local_time->tm_sec);

        SetTimeStruct(hourStr, 0);
        SetTimeStruct(minStr, 1);
        SetTimeStruct(secStr, 2);


        BeginDrawing();
        ClearBackground(DARKPURPLE);

        //if(IsKeyPressed(KEY_L)){x++;}
        //if(IsKeyPressed(KEY_G)){y++;}
        if(IsKeyPressed(KEY_L))
        {
            ring = !ring;
            if(ring){PlayMusicStream(ringTone);}
            else{StopMusicStream(ringTone);}
        }

        for(int i = 0; i<3; i++)
        {
            if(i == 0){destRect.x = -20.0f;}

            x = timeStructs[i].firstLetter;
            sourceRect = {150.0f*x, 180.0f*y, 150.0f, 180.0f};
            //destRect.x = 100.0f;
            DrawTexturePro(numTex, sourceRect, destRect, {0.0f, 0.0f}, 0.0f, WHITE);

            x = timeStructs[i].secondLetter;
            sourceRect = {150.0f*x, 180.0f*y, 150.0f, 180.0f};
            destRect.x += 160.0f;
            DrawTexturePro(numTex, sourceRect, destRect, {0.0f, 0.0f}, 0.0f, WHITE);

            
            x = 10;
            sourceRect = {150.0f*x, 180.0f*y, 150.0f, 180.0f};
            destRect.x += 160.0f;
            DrawTexturePro(numTex, sourceRect, destRect, {0.0f, 0.0f}, 0.0f, WHITE);

            destRect.x += 160.0f;
        }
        
        if(ring)
        {
            frameCounter++;
            if(frameCounter > delay)
            {
                curFrame++;
                if(curFrame >= animFrames){curFrame = 0;}
                nextFrameDataOffset = pengerGif.width*pengerGif.height*4*curFrame;
                UpdateTexture(pengerGifTex, ((unsigned char *)pengerGif.data) + nextFrameDataOffset);
                frameCounter = 0;
            }

            

            DrawTexture(pengerGifTex, 520, 450, WHITE);
        }
        else
        {
            DrawTexture(penger, 520, 500, WHITE);
        }

        EndDrawing();
    }
    

    CloseWindow();
    UnloadTexture(numTex);
    UnloadTexture(penger);
    UnloadImage(pengerGif);
    UnloadTexture(pengerGifTex);

    return 0;
}