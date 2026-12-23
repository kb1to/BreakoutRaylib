#pragma once
#include "raylib.h"
#include "background.h"
#include <stdio.h>

typedef enum{
    TOP,
    BOTTOM,
    LEFT,
    RIGHT,
    COUNT
}Border;

static const Rectangle borders[COUNT] = {
    {0,0,GAME_WIDTH,1},
    {0, GAME_HEIGHT,GAME_WIDTH, 1},
    {0,0,1,GAME_HEIGHT},
    {GAME_WIDTH,0,1,GAME_HEIGHT},
};


static  const Vector2 normals[COUNT] = {
    {0, 1},   
    {0, -1},  
    {1, 0},   
    {-1, 0}   
};

void print_normal(Vector2 normals[COUNT]);