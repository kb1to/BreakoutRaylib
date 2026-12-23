#include "ball.h"

void init_ball(Ball*b, AssetManager *am, Settings*settings, Paddle*p){
    b->ball_speed = settings->game.ball_speed*10;
    b->texture = &am->ball;
    b->d_rect = (Rectangle){
        p->d_rect.x,
        p->d_rect.y - b->texture->height - 10,
        b->texture->width/4.0f,
        b->texture->height/4.0f
    };
    b->s_rect = (Rectangle){
        0,0,b->texture->width, b->texture->height
    };
    b->active = true;
    b->rotation = (Vector2){0,0};
    b->velocity = (Vector2){b->ball_speed, b->ball_speed};
}

void drawBall(Ball*b){
    DrawTexturePro(*b->texture, b->s_rect, b->d_rect, (Vector2){0,0}, 0.0, WHITE);
}