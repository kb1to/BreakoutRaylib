#include "settings.h"
#include "background.h"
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
                if (settings->window.width == 1280 && settings->window.height == 720) {
                    settings->window.width = GAME_WIDTH;
                    settings->window.height = 1080;
                } else {
                    settings->window.width = 1280;
                    settings->window.height = 720;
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
                if (settings->game.ball_speed < 10) {
                    settings->game.ball_speed += 1;
                } else {
                    settings->game.ball_speed = 1;
                }
                break;

            case 5: 
                if (settings->game.paddle_speed < 10) {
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
        update_settings_from_file(gm->settings.setting_file, definitions);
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
    float colGap = 40.0f;
    float rowGap = 20.0f;
    float btnW = buttons[0].destination.width;
    float btnH = buttons[0].destination.height;

    float startX = (GAME_WIDTH - (btnW * 2 + colGap)) / 2.0f;
    float startY = (GAME_HEIGHT - (btnH * 3 + rowGap * 2)) / 2.0f;
    int rows = 3;

    BeginDrawing();
    ClearBackground(RAYWHITE);
    BeginMode2D(camera);
    drawBackground(bg);

    for (int i = 0; i < 6; i++) {
        int col = i / rows;
        int row = i % rows;

        buttons[i].destination.x = startX + col * (btnW + colGap);
        buttons[i].destination.y = startY + row * (btnH + rowGap);

        Button arrow = *button;
        arrow.destination.x = buttons[i].destination.x + (btnW * 0.75f);
        arrow.destination.y = buttons[i].destination.y + (btnH * 0.25f);
        arrow.destination.width /= 4.0f;
        arrow.destination.height /= 4.0f;

        check_hover(&buttons[i], camera);
        check_click_settings(&buttons[i], camera, i, settings);
        generate_text_button(&buttons[i], settings, i);
        drawButton(buttons[i]);
        DrawText(buttons[i].text,
                 buttons[i].destination.x + (btnW / 4.0f),
                 buttons[i].destination.y + (btnH / 4.0f),
                 26, WHITE);
        drawButton(arrow);
    }

    Button done = *button;
    done.destination.width /= 4.0f;
    done.destination.height /= 4.0f;
    done.destination.x = startX + 85;
    done.destination.y = startY - done.destination.height - 20.0f;



    check_done(&done, camera, settings, definitions, gm);
    DrawText("Save: ", startX, startY - done.destination.height - 20.0f, 28,WHITE);
    drawButton(done);

    Button back = *button;
    back.destination.width /= 4.0f;
    back.destination.height /= 4.0f;
    back.destination.x = GAME_WIDTH - 600;
    back.destination.y = startY - done.destination.height - 20.0f;
    DrawText("Back to menu: ", back.destination.x - 200, startY - back.destination.height - 20.0f, 28,WHITE);
    check_hover(&back,camera);
    check_back(&back, camera, gm);
    drawButton(back);

    EndMode2D();
    EndDrawing();
}