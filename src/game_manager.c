#include "game_manager.h"
#include <raylib.h>

void apply_settings_change(Settings* settings) {
        if(!IsWindowReady()) {
            if(settings->window.vsync) {
                SetConfigFlags(FLAG_VSYNC_HINT);
            }

        InitWindow(settings->window.width, settings->window.height, NAME);
        SetTargetFPS(60);

        if(settings->window.full_screen)
        {
            ToggleBorderlessWindowed();
        } 
        else 
        {
            SetWindowPosition(100, 100);
        }
        return;
        }
        if(settings->window.vsync) {
            SetWindowState(FLAG_VSYNC_HINT);
        } 
        else 
        {
        ClearWindowState(FLAG_VSYNC_HINT);
        }
        bool is_fullscreen = IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE);
        if(settings->window.full_screen) {
            if(!is_fullscreen) 
            {
                ToggleBorderlessWindowed();
            }
        } 
        else 
        {
            if(is_fullscreen)
            {
                ToggleBorderlessWindowed();
            }
            if(GetScreenWidth() != settings->window.width || GetScreenHeight() != settings->window.height) {
                SetWindowSize(settings->window.width, settings->window.height);
            }
        }
}


void load_game_settings(GameManager*gm, Setting_Definition* defs){
    if(!gm->game_loaded){
        FILE* file = fopen(BRICKS_FILE, "r");
        update_settings_from_file(file,defs);
        gm->game_loaded = true;
    }
}