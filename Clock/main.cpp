#include <iostream>
#include <chrono>
#include <ctime>

#include <string>
#include <raylib.h>

#include "Clock.h"
#include "TimeSettings.h"

using namespace std;


int main()
{
    //cout << "Done" << endl;

    InitWindow(1280, 800, "PenguClock");
    InitAudioDevice();

    ClockI clock;
    clock.Init();

    TimeSettings timerSettings;
    timerSettings.Init();
    
    int scene = 0;

    while (!WindowShouldClose())
    {
        clock.Update();
        BeginDrawing();
        ClearBackground(DARKPURPLE);
        timerSettings.Update(clock);

        if(IsKeyDown(KEY_R)){scene = 1;}
        if(IsKeyDown(KEY_T)){scene = 0;}

        if(scene == 0)
        {
            clock.Render();
        }
        else
        {
            timerSettings.Render();
        }
        

        EndDrawing();
    }
    
    clock.Delete();
    timerSettings.Delete();
    CloseWindow();

    return 0;
}