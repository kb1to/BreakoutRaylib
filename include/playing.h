#pragma once
#include "ball.h"
void draw_playing(Camera2D* camera, Background*background, Ball_List *bl, Paddle*paddle, BricksList*list,GameManager*gm);

void check_click_prepare(Button*button, Camera2D*camera, GameManager*gm);

void draw_prepare(Camera2D* camera, Background*background, Button* button, GameManager* gm);

void get_input(GameManager*gm, Camera2D* camera, Background*bg);