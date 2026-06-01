#include "TimeSettings.h"

void TimeSettings::Init()
{
    numberTex = LoadTexture("digits.png");
    for(int i = 0; i<6; i++)
    {
        timeNums[i] = 0;
    }
}

void TimeSettings::Update(ClockI &clock)
{
    if(IsKeyPressed(KEY_RIGHT)){
        index++;
    }
    else if(IsKeyPressed(KEY_LEFT)){
        index--;
    }

    if(index < 0){index = 5;}
    else if(index > 5){index = 0; }

    if(IsKeyPressed(KEY_UP)){
        timeNums[index]++;
    }

    if(IsKeyPressed(KEY_DOWN)){
        timeNums[index]--;
    }

    timeNums[0] = Clamp(timeNums[0],0, 2);
    if(timeNums[0] == 1){timeNums[1] = Clamp(timeNums[1],0, 9);}
    if(timeNums[0] == 2){timeNums[1] = Clamp(timeNums[1],0, 4);}

    timeNums[2] = Clamp(timeNums[2], 0, 5);
    timeNums[3] = Clamp(timeNums[3], 0, 9);

    timeNums[4] = Clamp(timeNums[4], 0, 5);
    timeNums[5] = Clamp(timeNums[5], 0, 9);

    //Check for ring
    string timeNumStr = "";
    for(int i = 0; i<6; i++)
    {
        timeNumStr += to_string(timeNums[i]);
    }

    
    if(timeNumStr == clock.timeStr && (timeNumStr.size() > 0 && clock.timeStr.size() > 0))
    {
        clock.ring = true;
        clock.StartPlaying();
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    
}

void TimeSettings::Render()
{
    Rectangle destRect = {0.0f, 200.0f, 200.0f, 200.0f};
    for(int i = 0; i<6; i++)
    {
        int num = timeNums[i];
        Rectangle sourceRect = {150.0f*num, 0.0f, 150.0f, 180.0f};
        DrawTexturePro(numberTex, sourceRect, destRect, {0.0f, 0.0f}, 0.0f, WHITE);
        
        if(i %2 != 0)
        {
            int x = 10;
            sourceRect = {150.0f*x, 180.0f, 150.0f, 180.0f};
            destRect.x += 160.0f;
            DrawTexturePro(numberTex, sourceRect, destRect, {0.0f, 0.0f}, 0.0f, WHITE);
        }
        destRect.x += 160.0f;

        if(i == index-1)
        {
            DrawRectangleLinesEx({destRect.x + 10.0f, destRect.y, 170.0f, 200.0f}, 4.0f, BLACK);
        }
    }
}

void TimeSettings::Delete()
{
    UnloadTexture(numberTex);
}