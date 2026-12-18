#pragma  once
#include "bricks.h"


typedef struct{
    Texture2D* texture;
    Rectangle s_rect;
    Rectangle d_rect;
    float paddle_speed;
}Paddle;

void init_paddle(Paddle*p, AssetManager *am, Settings*settings);

void drawPaddle(Paddle*p);