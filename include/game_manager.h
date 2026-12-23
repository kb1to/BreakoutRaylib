
#pragma once
#include "parser.h"
#include "raylib.h"

#define NAME "Breakout"


typedef enum{
    SETTINGS,
    MENU,
    PLAYING,
    PLAYING_PREPARE,
    END
}State;

typedef struct {
    State state;
    Settings settings;
    bool window_active;
    bool game_loaded;
    bool game_playing;
    bool bricks;
    int balls;
    int actual_score;
    int high_score;
    int bricks_cracked;
}GameManager;



void apply_settings_change(Settings* settings) ;

void load_game_settings(GameManager*gm, Setting_Definition* defs);
