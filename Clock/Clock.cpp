#include "Clock.h"

void ClockI::SetTimeStruct(string timeStr, int index)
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

void ClockI::Init()
{
    numTex = LoadTexture("digits.png");
    penger = LoadTexture("Penger.png");
    pengerGif = LoadImageAnim("Rocket.gif", &animFrames);
    pengerGifTex = LoadTextureFromImage(pengerGif);

    ringTone  = LoadMusicStream("STOMP.ogg");
}

void ClockI::Update()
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
}

void ClockI::StartPlaying(){
    PlayMusicStream(ringTone);
}

void ClockI::Render()
{
        if(IsKeyPressed(KEY_L) && ring)
        {
            ring = false;
            StopMusicStream(ringTone);
        }

        timeStr = "";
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

            timeStr += to_string(timeStructs[i].firstLetter);
            timeStr += to_string(timeStructs[i].secondLetter);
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
}

void ClockI::Delete()
{
    UnloadTexture(numTex);
    UnloadTexture(penger);
    UnloadImage(pengerGif);
    UnloadTexture(pengerGifTex);
    UnloadMusicStream(ringTone);
}