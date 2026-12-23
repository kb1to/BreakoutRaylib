#include "asset_manager.h"
#include "bricks.h"
#include "game_manager.h"
#include "paddle.h"
#include "parser.h"
#include "background.h"
#include "raylib.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "button.h"
#include "menu.h"
#include "settings.h"
#include <math.h>
#include "ball.h"
#include "playing.h"
#include "game_logic.h"


int main(void){

    GameManager game_manager = {0};
    game_manager.settings.setting_file = fopen(SETTINGS_FILE, "r");

    Paddle paddle = {0};
    Ball ball = {0};
    BricksList brick_list = {0};


    AssetManager asset_manager = {0};

    Setting_Definition definitions[7] = {
        {"width",       SETTING_INT,  &game_manager.settings.window.width},
        {"height",      SETTING_INT,  &game_manager.settings.window.height},
        {"vsync",       SETTING_BOOL, &game_manager.settings.window.vsync},
        {"fullscreen",  SETTING_BOOL, &game_manager.settings.window.full_screen},
        {"ballcount",   SETTING_INT, &game_manager.settings.game.ball_count},
        {"ballspeed",   SETTING_INT, &game_manager.settings.game.ball_speed},
        {"paddlespeed", SETTING_INT, &game_manager.settings.game.paddle_speed}
    };

    Asset_Definiton assets[13] = {
        {"ball", &asset_manager.ball},
        {"bg", &asset_manager.background},
        {"paddle", &asset_manager.paddle},
        {"green",&asset_manager.brick_green},
        {"orange",&asset_manager.brick_orange},
        {"yellow", &asset_manager.brick_yellow},
        {"red", &asset_manager.brick_red},
        {"green_crack", &asset_manager.brick_green_crack},
        {"orange_crack", &asset_manager.brick_orange_crack},
        {"yellow_crack",&asset_manager.brick_yellow_crack},
        {"red_crack", &asset_manager.brick_red_crack},
        {"Button",&asset_manager.button_sprite},
        {"title", &asset_manager.title},
    };



    const float srcWidth = 182.0f;
    const float srcHeight = 191.0f;

    const float destWidth = 182.0f;
    const float destHeight = 191.0f;

    update_settings_from_file(game_manager.settings.setting_file, definitions);
    apply_settings_change(&game_manager.settings);
    init_assets(assets);
    Background background = {0};
    init_background(&background, &asset_manager.background);

    const float centerX = (GAME_WIDTH/2.0f) - destWidth + 70.0f;
    const float menuStartY = (GAME_HEIGHT/2.0f) - 25.0f;

    const float emptyWidth = 427;
    const float emptyHeight = 190;

   

    Button buttons[BUTTON_COUNT] = {
        {
            BUTTON_BACK,
            &asset_manager.button_sprite,
            {197, 1190, srcWidth, srcHeight},
            {401, 1190, srcWidth, srcHeight},
            {40, 40, destWidth / 2, destHeight / 2},
            false,
            ""
        },
        {
            BUTTON_PLAY,
            &asset_manager.button_sprite,
            {197, 972, srcWidth, srcHeight},
            {401, 972, srcWidth, srcHeight},
            {centerX - 80.0f, menuStartY, destWidth, destHeight},
            false,
            ""
        },
        {
            BUTTON_SETTINGS,
            &asset_manager.button_sprite,
            {3093, 319, srcWidth, srcHeight},
            {3297, 319, srcWidth, srcHeight},
            {centerX + destWidth + 40.0f, menuStartY, destWidth, destHeight},
            false,

            ""
        },
        {
            BUTTON_EMPTY,
            &asset_manager.button_sprite,
            {   172, 433, emptyWidth, emptyHeight},
            {629, 433, emptyWidth, emptyHeight},
            {centerX, menuStartY , emptyWidth, emptyHeight},
            false,
            ""
        }
    };

    Button buttons_settings[6] = {
        {
            BUTTON_EMPTY,
            &asset_manager.button_sprite,
            {   172, 433, emptyWidth, emptyHeight},
            {629, 433, emptyWidth, emptyHeight},
            {centerX, menuStartY , emptyWidth, emptyHeight},
            false,
            ""
        },
        {
            BUTTON_EMPTY,
            &asset_manager.button_sprite,
            {   172, 433, emptyWidth, emptyHeight},
            {629, 433, emptyWidth, emptyHeight},
            {centerX, menuStartY , emptyWidth, emptyHeight},
            false,
            ""
        },
        {
            BUTTON_EMPTY,
            &asset_manager.button_sprite,
            {   172, 433, emptyWidth, emptyHeight},
            {629, 433, emptyWidth, emptyHeight},
            {centerX, menuStartY , emptyWidth, emptyHeight},
            false,
            ""
        },
        {
            BUTTON_EMPTY,
            &asset_manager.button_sprite,
            {   172, 433, emptyWidth, emptyHeight},
            {629, 433, emptyWidth, emptyHeight},
            {centerX, menuStartY , emptyWidth, emptyHeight},
            false,
            ""
        },
        {
            BUTTON_EMPTY,
            &asset_manager.button_sprite,
            {   172, 433, emptyWidth, emptyHeight},
            {629, 433, emptyWidth, emptyHeight},
            {centerX, menuStartY , emptyWidth, emptyHeight},
            false,
            ""
        },
        {
            BUTTON_EMPTY,
            &asset_manager.button_sprite,
            {   172, 433, emptyWidth, emptyHeight},
            {629, 433, emptyWidth, emptyHeight},
            {centerX, menuStartY , emptyWidth, emptyHeight},
            false,
            ""
        }
    };

    Setting_Definition defs[3] = {
        {"rows", SETTING_INT,  &brick_list.rows},
        {"collumns", SETTING_INT,  &brick_list.cols},
        {"top_space_px", SETTING_INT, &brick_list.top_space},
    };


    if(IsCursorHidden()){
        ShowCursor();
    }

    game_manager.state = MENU;
    bool running = true;

    init_paddle(&paddle, &asset_manager, &game_manager.settings);

    Ball_List balls = {0};
    
    load_score_from_file(&game_manager);

    while(!WindowShouldClose() && running){
        float scale_x = (float)GetScreenWidth() / GAME_WIDTH;
        float scale_y = (float)GetScreenHeight() / GAME_HEIGHT;

        float scale = fminf(scale_x, scale_y);

        float DeltaTime = GetFrameTime();


        Camera2D camera = {0};

        camera.offset = (Vector2){
            (GetScreenWidth() - GAME_WIDTH * scale) / 2.0f,
            (GetScreenHeight() - GAME_HEIGHT * scale) / 2.0f
        };

        camera.target = (Vector2){0, 0};
        camera.zoom = scale;

        

        switch (game_manager.state)
        {
            case MENU:
                menu_check_click(buttons, &game_manager, camera);
                draw_menu(&background, &camera, buttons, &asset_manager);
            break;
            case END:
                running = false;
                break;
            case SETTINGS:
                draw_settings(&background, buttons_settings, camera, &game_manager.settings, &buttons[BUTTON_PLAY], definitions, &game_manager);
                break;
            case PLAYING_PREPARE:
                if(!game_manager.balls){
                    init_paddle(&paddle,&asset_manager,&game_manager.settings);
                    init_ball(&ball, &asset_manager, &game_manager.settings, &paddle);
                    init_ball_list(&balls, &asset_manager, &game_manager, &paddle);
                    draw_end(&camera, &background, &game_manager);
                }
                draw_prepare(&camera, &background, &buttons[BUTTON_PLAY], &game_manager);
                if(!game_manager.game_loaded)
                {
                    load_game_settings(&game_manager, defs);
                    brick_list.list = (Brick**)calloc(brick_list.cols*brick_list.rows, sizeof(Brick*));
                }
                break;
            case PLAYING:
                if(!game_manager.bricks){
                    init_bricks(&brick_list, &asset_manager);
                    game_manager.bricks = true;
                }
                if(!get_active_balls(&balls, &game_manager.balls) || game_manager.bricks_done == brick_list.count){
                    game_manager.game_playing = false;
                    draw_end(&camera, &background,&game_manager);
                    WaitTime(5);
                    draw_end(&camera, &background,&game_manager);
                    if(game_manager.actual_score > game_manager.high_score){
                        game_manager.high_score = game_manager.actual_score;
                    }
                
                    game_manager.actual_score = 0;
                    rewrite_score_file(&game_manager);
                    game_manager.state = MENU;
                    game_manager.balls = 0;
                    game_manager.bricks_done = 0;
                    for(int i = 0; i < brick_list.count; ++i){
                            brick_list.list[i]->done = false;
                            brick_list.list[i]->cracked = false;
                    }
                    continue;
                }
                float clamped_dt = fminf(DeltaTime,0.05f);
                int steps = (int)ceilf(clamped_dt/0.004f);
                if (steps < 1) 
                {
                    steps = 1;
                }
                float sub_dt = clamped_dt / (float)steps;
                get_input(&game_manager, &camera, &background);
                for(int s = 0; s < steps; ++s){
                    process_input(&paddle, sub_dt);
                    ball_gravity(&balls, sub_dt);
                    check_paddle_collision(&balls, &paddle);
                    check_brick_collision(&brick_list, &balls, &game_manager);
                }
                draw_playing(&camera, &background, &balls, &paddle, &brick_list,&game_manager);
                break;
            default:

            break;
        }



    }
    unload_assets(assets);
    CloseWindow();

    return 0;
}
