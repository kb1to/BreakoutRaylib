#include "menu.h"
#include "asset_manager.h"
#include "background.h"
#include "button.h"
#include "game_manager.h"
#include <raylib.h>

void menu_check_click(Button buttons[BUTTON_COUNT], GameManager* gm, Camera2D camera){
    for(int button = 0; button < BUTTON_COUNT; ++button)
    {
        if(check_hover(&buttons[button], camera) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            switch (buttons[button].type) {
                case BUTTON_PLAY:
                    {
                        gm->state = PLAYING_PREPARE;
                        break;
                    }
                case BUTTON_SETTINGS:
                    gm->state = SETTINGS;
                    break;
                case BUTTON_BACK:
                    gm->state = END;
                    break;
                case BUTTON_EMPTY:
                    break;
                case BUTTON_COUNT:
                    break;
            }
        }
    }
}


void draw_menu(Background *background, Camera2D *camera, Button buttons[BUTTON_COUNT], AssetManager*am)
{
    BeginDrawing();

    ClearBackground(RAYWHITE);

    BeginMode2D(*camera);


    drawBackground(background);
     for(int button = 0; button < BUTTON_COUNT; ++button){
        check_hover(&buttons[button], *camera);
    }
    DrawTexture(am->title, buttons[BUTTON_PLAY].destination.x, 60, RAYWHITE);
    drawButton(buttons[BUTTON_PLAY]);
    drawButton(buttons[BUTTON_SETTINGS]);
    drawButton(buttons[BUTTON_BACK]);
   
    EndMode2D();

    EndDrawing();
}
