#include "game_manager.h"

void init_settings_change(GameManager gm){
    if(gm.window_active){
        CloseWindow();
        gm.window_active = false;
    }
    
    if(gm.settings.window.vsync){
        SetConfigFlags(FLAG_VSYNC_HINT);
    }
    if(gm.settings.window.full_screen){
        SetConfigFlags(FLAG_FULLSCREEN_MODE);
    }

    InitWindow(gm.settings.window.width,gm.settings.window.height, NAME);
    SetWindowPosition(100, 100);

}
