#ifndef CLOCK_H
#define CLOCK_H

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

class ClockI
{
private:
    Music ringTone;
    int x = 0;
    int y = 0;
    int animFrames = 0;

    Texture2D numTex;
    Texture2D penger;
    Image pengerGif;
    Texture2D pengerGifTex;

    Rectangle sourceRect = {150.0f*x, 0.0f, 150.0f, 180.0f};
    Rectangle destRect = {100.0f, 200.0f, 200.0f, 200.0f};

    int frameCounter = 0;
    int delay = 30;
    int curFrame = 0;
    int nextFrameDataOffset = 0;

    
    TimeStruct timeStructs[3];
    void SetTimeStruct(string timeStr, int index);
public:
string timeStr = "";
bool ring = false;
    void Init();
    void StartPlaying();
    void Update();
    void Render();
    void Delete();
};

#endif