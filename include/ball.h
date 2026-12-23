#pragma once
#include "paddle.h"
#include <raylib.h>

typedef struct{
    Texture2D* texture;
    Rectangle s_rect;
    Rectangle d_rect;
    float ball_speed;
    Vector2 rotation;
    bool active;
    Vector2 reflect;
    Vector2 velocity;
}Ball;

typedef struct{
    Ball**list;
    int count;
    int active_count;
}Ball_List;



void init_ball(Ball*b, AssetManager *am, Settings*settings, Paddle*p);

void drawBall(Ball*b);