
#pragma once
#include "parser.h"
#include "raylib.h"

#define NAME "Breakout"


typedef enum{
    SETTINGS,
    MENU,
    PLAYING,
    END
}State;

typedef struct {
    State state;
    Settings settings;
    bool window_active;
}GameManager;



void init_settings_change(GameManager gm);