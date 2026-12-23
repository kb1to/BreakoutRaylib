#include "settings.h"
#include "background.h"
#include "button.h"
#include "game_manager.h"
#include "parser.h"
#include "raylib.h"
void generate_text_button(Button* button, Settings* settings, int iterator) {
    switch (iterator) {
        case 0:
            sprintf(button->text, "res: %dx%d",
                    settings->window.width, settings->window.height);
            break;
        case 1:
            if (settings->window.vsync) {
                sprintf(button->text, "vsync: true");
            } else {
                sprintf(button->text, "vsync: false");
            }
            break;
        case 2:
            if (settings->window.full_screen) {
                sprintf(button->text, "fullscreen: true");
            } else {
                sprintf(button->text, "fullscreen: false");
            }
            break;
        case 3:
            sprintf(button->text, "ball count: %d",
                    settings->game.ball_count);
            break;
        case 4:
            sprintf(button->text, "ball speed: %d",
                    settings->game.ball_speed);
            break;
        case 5:
            sprintf(button->text, "paddle speed: %d",
                    settings->game.paddle_speed);
            break;
    }
}

void generate_settings_file(Settings* settings){
    char new_path[128];
    sprintf(new_path, "%s.temp", SETTINGS_FILE);
    
    FILE* file = fopen(new_path, "w");

    fprintf(file, "width = %d\n", settings->window.width);
    fprintf(file, "height = %d\n", settings->window.height);
    if(settings->window.vsync){
        fprintf(file, "vsync = true\n");
    }
    else{
        fprintf(file, "vsync = false\n");
    }
    if(settings->window.full_screen){
        fprintf(file, "fullscreen = true\n");
    }
    else{
        fprintf(file, "fullscreen = false\n");
    }
    fprintf(file, "ballcount = %d\n", settings->game.ball_count);
    fprintf(file, "ballspeed = %d\n", settings->game.ball_speed);
    fprintf(file, "paddlespeed = %d\n", settings->game.paddle_speed);

    fclose(file);
    rename(new_path, SETTINGS_FILE);
}

void check_click_settings(Button* button, Camera2D camera, int iterator, Settings* settings) {
    if (check_hover(button, camera) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        switch (iterator) {
            case 0: 
                if (settings->window.width == 720 && settings->window.height ==  960) {
                    settings->window.width = GAME_WIDTH;
                    settings->window.height = GAME_HEIGHT;
                } else {
                    settings->window.width = 720;
                    settings->window.height = 960;
                }
                break;

            case 1: 
                if (settings->window.vsync) {
                    settings->window.vsync = false;
                } else {
                    settings->window.vsync = true;
                }
                break;

            case 2: 
                if (settings->window.full_screen) {
                    settings->window.full_screen = false;
                } else {
                    settings->window.full_screen = true;
                }
                break;

            case 3:
                if (settings->game.ball_count < 5) {
                    settings->game.ball_count += 1;
                } else {
                    settings->game.ball_count = 1;
                }
                break;

            case 4: 
                if (settings->game.ball_speed < 3) {
                    settings->game.ball_speed += 1;
                } else {
                    settings->game.ball_speed = 1;
                }
                break;

            case 5: 
                if (settings->game.paddle_speed < 3) {
                    settings->game.paddle_speed += 1;
                } else {
                    settings->game.paddle_speed = 1;
                }
                break;
        }
    }
}



void check_done(Button*button, Camera2D camera, Settings* settings, Setting_Definition*definitions, GameManager*gm){
    if (check_hover(button, camera) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        generate_settings_file(settings);
        if (gm->settings.setting_file) {
            fclose(gm->settings.setting_file);
        }
    gm->settings.setting_file = fopen(SETTINGS_FILE, "r");
    if (gm->settings.setting_file) {
        update_settings_from_file(gm->settings.setting_file, definitions);
        fclose(gm->settings.setting_file);
        gm->settings.setting_file = NULL;
        }
        apply_settings_change(settings);
    }
}

void check_back(Button*button, Camera2D camera, GameManager*gm){
     if (check_hover(button, camera) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        gm->state = MENU;
        puts("INSIDE: CHECK-BACK");
     }
}


void draw_settings(Background* bg, Button buttons[6], Camera2D camera, Settings* settings,
                   Button* button, Setting_Definition* definitions, GameManager* gm) {
   float collum_gap = 20.0f;
   float row_gap = 35.0f;
   float height = buttons[0].destination.height*0.7;
   float width =  buttons[0].destination.width*0.7;
   float start_x = (GAME_WIDTH / 2) - ((width+collum_gap));
   float start_y = (GAME_HEIGHT / 2) - ((height+row_gap));
   float unit_height = row_gap + height;

   Button arrow_template = *button;
   arrow_template.destination.height = height/4;
   arrow_template.destination.width = width/8;
  
   

   BeginDrawing();
   ClearBackground(RAYWHITE);
   BeginMode2D(camera);
   drawBackground(bg);
   

   for(int button = 0; button < 6; ++button){
        Button bt = buttons[button];
        bt.destination.height = height;
        bt.destination.width = width;
        bt.destination.x = start_x;
        if(button < 3){
            bt.destination.y = start_y + button*unit_height;
        }
        else if(button >= 3){
            bt.destination.x = (GAME_WIDTH / 2) + collum_gap*2;
            bt.destination.y = start_y + (button - 3)*unit_height;
        }
        check_click_settings(&bt, camera, button, settings);
        generate_text_button(&bt, settings, button);
        drawButton(bt);
        DrawText(bt.text, bt.destination.x + 20, bt.destination.y + (bt.destination.height / 4) + 10, 18, WHITE);
        arrow_template.destination.x = bt.destination.x +  (bt.destination.width/ 4 * 3);
        arrow_template.destination.y = bt.destination.y + (bt.destination.height / 4);
        drawButton(arrow_template);
   }

   Button save = arrow_template;
   save.destination.x = start_x + width/8 + 20;
   save.destination.y = 95;

   Button back = arrow_template;
   back.destination.x = (GAME_WIDTH / 2.0f) + (collum_gap*2.0f) + (width) - (width/8.0f);
   back.destination.y = 95;

   check_done(&save, camera, settings, definitions, gm);
   check_back(&back, camera, gm);

   DrawText("Save: ", start_x, 100.0f, 18.0f, WHITE);
   drawButton(save);
   DrawText("Back: ", (GAME_WIDTH / 2.0f) + (collum_gap*2.0f) + (width) -  (width/8.0f) -55.0f, 100.0f, 18.0f, WHITE);
   drawButton(back);

   EndMode2D();
   EndDrawing();
}