#include "background.h"

void init_background(Background* bg, Texture2D* texture){
    bg->texture = texture;
    bg->destination = (Rectangle){
        0,
        0,
        GAME_WIDTH,
        GAME_HEIGHT
    };
}

void drawBackground(Background*bg){
    Rectangle source = {
        0,0,bg->texture->width, bg->texture->height
    };   
    DrawTexturePro(*bg->texture, source, bg->destination, (Vector2){0,0}, 0.0f, WHITE);
}
