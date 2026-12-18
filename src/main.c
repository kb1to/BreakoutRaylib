#include "asset_manager.h"
#include "bricks.h"
#include "game_manager.h"
#include "parser.h"
#include "background.h"
#include "raylib.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "button.h"
#include "menu.h"
#include "settings.h"
#include <math.h>
#include "ball.h"
#include "playing.h"

void init_bricks(BricksList* list, AssetManager* am) {

    int gap = 5;

    int width = (GAME_WIDTH - 40 - gap * (list->cols - 1))
                / list->cols;

    int availableHeight = GAME_HEIGHT / 2 - list->top_space;

    int height = (availableHeight - gap * (list->rows - 1))
                 / list->rows;

    Rectangle src = {
        0, 0,
        am->brick_green.width,
        am->brick_green.height
    };

    for(int row = 0; row < list->rows; ++row) {

        for(int col = 0; col < list->cols; ++col) {

            Brick* brick = (Brick*)calloc(1, sizeof(Brick));

            brick->color = row % 4;

            switch(brick->color) {

                case GREEN_b:
                    brick->texture = &am->brick_green;
                    brick->texture_crack = &am->brick_green_crack;
                    break;

                case YELLOW_b:
                    brick->texture = &am->brick_yellow;
                    brick->texture_crack = &am->brick_yellow_crack;
                    break;

                case ORANGE_b:
                    brick->texture = &am->brick_orange;
                    brick->texture_crack = &am->brick_orange_crack;
                    break;

                case RED_b:
                    brick->texture = &am->brick_red;
                    brick->texture_crack = &am->brick_red_crack;
                    break;
            }

            brick->src = src;

            brick->dst = (Rectangle){
                20 + (col * (width + gap)),
                (list->top_space) + (row * (height + gap)),
                width,
                height
            };

            list->list[col + row * list->cols] = brick;
            list->count++;
        }
    }
}

void drawBricks(BricksList*list, Background*bg, Camera2D*camera){
    BeginDrawing();
    ClearBackground(RAYWHITE);
    BeginMode2D(*camera);
    drawBackground(bg);
    for(size_t i = 0; i < list->count; ++i)
    {
        DrawTexturePro(*list->list[i]->texture, list->list[i]->src, list->list[i]->dst, (Vector2){0,0}, 0, RAYWHITE);
    }
    EndMode2D();
    EndDrawing();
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

    while(!WindowShouldClose() && running){
        float scale_x = (float)GetScreenWidth() / GAME_WIDTH;
        float scale_y = (float)GetScreenHeight() / GAME_HEIGHT;

        float scale = fminf(scale_x, scale_y);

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
            drawBricks(&brick_list,&background,&camera);
            break;
        default:
            
            break;
        }


        
    }
    unload_assets(assets);
    CloseWindow();
    
    

    return 0;
}