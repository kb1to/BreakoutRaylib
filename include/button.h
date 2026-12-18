#pragma once
#include "game_manager.h"
#include <raylib.h>

typedef enum {
    BUTTON_BACK,
    BUTTON_PLAY,
    BUTTON_SETTINGS,
    BUTTON_EMPTY,
    BUTTON_COUNT
} ButtonType;

typedef enum{
    RESOLUTION,
    VSYNC,
    FULLSCREEN,
    BALLCOUNT,
    BALLSPEED,
    PADDLESPEED,
    NOTHING,
}Empty_Type;



typedef struct {
    ButtonType type;
    Texture2D *texture;
    Rectangle source_normal;
    Rectangle source_hover;
    Rectangle destination;
    bool hovered;
    char text[64];
} Button;




bool check_hover(Button* button, Camera2D camera);


void drawButton(Button button);
