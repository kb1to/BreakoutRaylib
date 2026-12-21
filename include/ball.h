#pragma once
#include "paddle.h"

typedef struct{
    Texture2D* texture;
    Rectangle s_rect;
    Rectangle d_rect;
    float ball_speed;
}Ball;

typedef struct{
    Ball**list;
    int count;
}Ball_List;



void init_ball(Ball*b, AssetManager *am, Settings*settings, Paddle*p);

void drawBall(Ball*b);