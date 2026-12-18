#pragma once
#include "asset_manager.h"

#define GAME_WIDTH  1920.0
#define GAME_HEIGHT 1080.0

typedef struct 
{
    Texture2D* texture;
    Rectangle destination;
}Background;

void init_background(Background* bg, Texture2D* texture);

void drawBackground(Background*bg);