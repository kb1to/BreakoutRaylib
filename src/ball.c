#include "ball.h"

void init_ball(Ball*b, AssetManager *am, Settings*settings, Paddle*p){
    b->ball_speed = settings->game.ball_speed;
    b->texture = &am->ball;
    b->d_rect = (Rectangle){
        p->d_rect.x,
        p->d_rect.y - b->texture->height - 20,
        b->texture->width/3,
        b->texture->height/3
    };
    b->s_rect = (Rectangle){
        0,0,b->texture->width, b->texture->height
    };
}

void drawBall(Ball*b){
    DrawTexturePro(*b->texture, b->s_rect, b->d_rect, (Vector2){0,0}, 0.0, WHITE);
}