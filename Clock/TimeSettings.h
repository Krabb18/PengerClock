#ifndef TIMESETTINGS_H
#define TIMESETTINGS_H

#include <iostream>
#include <raylib.h>
#include <raymath.h>
#include <chrono>
#include <ctime>
#include <thread>
#include "Clock.h"

using namespace std;

class TimeSettings
{
private:
    int timeNums[7];
    int index = 0;

    Texture2D numberTex; //Update this to not load the same texture twice
public:
    
    void Init();
    void Update(ClockI &clock);
    void Render();
    void Delete();
};

#endif
