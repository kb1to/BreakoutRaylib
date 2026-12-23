#pragma once
#include "raylib.h"

#define GAME_WIDTH  1024.0f 
#define GAME_HEIGHT 768.0f

typedef struct 
{
    Texture2D* texture;
    Rectangle destination;
}Background;

void init_background(Background* bg, Texture2D* texture);

void drawBackground(Background*bg);