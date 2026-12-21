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
#include <string.h>
#include "button.h"
#include "menu.h"
#include "settings.h"
#include <math.h>
#include "ball.h"
#include "playing.h"


void process_input(Paddle* paddle, float DT){
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        if(paddle->d_rect.x <= 0){
            paddle->d_rect.x = 0;
        }
        else {
            paddle->d_rect.x -= DT*paddle->paddle_speed*200;
        }
        
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        if(paddle->d_rect.x + paddle->d_rect.width >= GAME_WIDTH){
            paddle->d_rect.x = GAME_WIDTH - paddle->d_rect.width;
        }
        else {
            paddle->d_rect.x += DT*paddle->paddle_speed*200;
        }
    }

}

void ball_impact(Ball_List* bl, BricksList* brl, Paddle*p){
    for(int i = 0; i < bl->count; ++i){
        
    }
}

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

    Asset_Definiton assets[12] = {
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

    const float centerX = (GAME_WIDTH - destWidth) / 2.0f;
    const float menuStartY = (GAME_HEIGHT - (destHeight * 2 + 40.0f)) / 2.0f;

    const float emptyWidth = 427;
    const float emptyHeight = 190;

    init_paddle(&paddle,&asset_manager,&game_manager.settings);
    init_ball(&ball, &asset_manager, &game_manager.settings, &paddle);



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
        {centerX - 40.0f, menuStartY + 40.0f, destWidth, destHeight},
        false,
        ""
    },
    {
        BUTTON_SETTINGS,
        &asset_manager.button_sprite,
        {3093, 319, srcWidth, srcHeight},
        {3297, 319, srcWidth, srcHeight},
        {centerX + destWidth + 40.0f, menuStartY + 40.0f, destWidth, destHeight},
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
    balls.list = (Ball**)calloc(5,sizeof(Ball*));
    balls.count = game_manager.settings.game.ball_count;
    for(int i = 0; i < balls.count; ++i){
        Ball* ball = (Ball*)calloc(1, sizeof(Ball));
        init_ball(ball, &asset_manager, &game_manager.settings, &paddle);
        ball->d_rect.x += i * 40;
        balls.list[i] = ball;
    }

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
            draw_menu(&background, &camera, buttons);
            break;
        case END:
            running = false;
            break;
        case SETTINGS:
            draw_settings(&background, buttons_settings, camera, &game_manager.settings, &buttons[BUTTON_PLAY], definitions, &game_manager);
            break;
        case PLAYING_PREPARE:
            draw_prepare(&camera, &background, &buttons[BUTTON_PLAY], &game_manager);
            if(!game_manager.game_loaded)
            {
                load_game_settings(&game_manager, defs);
                brick_list.list = (Brick**)calloc(brick_list.cols*brick_list.rows, sizeof(Brick*));
            }
            break;
        case PLAYING:
            get_input(&game_manager, &camera, &background);
            if(!game_manager.bricks){
                init_bricks(&brick_list, &asset_manager);
                game_manager.bricks = true;
            }
            process_input(&paddle, DeltaTime);
            draw_playing(&camera, &background, &balls, &paddle, &brick_list, game_manager.settings.game.ball_count);
            break;
        default:
            
            break;
        }


        
    }
    unload_assets(assets);
    CloseWindow();
    
    

    return 0;
}