#include "paddle.h"
void init_paddle(Paddle*p, AssetManager *am, Settings*settings){
    p->texture = &am->paddle;
    p->paddle_speed = settings->game.paddle_speed;
    p->d_rect = (Rectangle){
        (GAME_WIDTH/2) - (p->texture->width/2),
        (GAME_HEIGHT) - (p->texture->height*2),
        p->texture->width/3,
        p->texture->height/3
    };
    p->s_rect = (Rectangle){
        0,0,p->texture->width, p->texture->height
    };
}

void drawPaddle(Paddle*p){
    DrawTexturePro(*p->texture, p->s_rect, p->d_rect, (Vector2){0,0}, 0, WHITE);
}