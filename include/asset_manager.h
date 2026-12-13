#pragma once
#include "raylib.h"
#include "game_manager.h"

#define FONT ".png"
#define MEDIA_FOLDER "media/"

typedef struct{
    char*name;
    Texture2D* target;
}Asset_Definiton;

typedef struct {
    Texture2D ball;
    Texture2D background;
    Texture2D paddle;
    Texture2D brick_green;
    Texture2D brick_orange;
    Texture2D brick_red;
    Texture2D brick_yellow;
    Texture2D brick_green_crack;
    Texture2D brick_orange_crack;
    Texture2D brick_red_crack;
    Texture2D brick_yellow_crack;
    Texture2D button_sprite;
}AssetManager;

void init_assets(Asset_Definiton assets[12]);

void unload_assets(Asset_Definiton assets[12]);