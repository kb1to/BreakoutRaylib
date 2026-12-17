#include "game_manager.h"
#include "parser.h"
#include "background.h"
#include "raylib.h"
#include <math.h>
#include "button.h"
#include "menu.h"

void draw_settings(Background *bg, Button buttons[BUTTON_COUNT], Camera2D camera){
    const int count = 6;
    const float offset = 10.0f;
    const float shiftRight = 150.0f;

    Button template = buttons[BUTTON_EMPTY];

    const float center = GAME_WIDTH / 2.0f + shiftRight;

    const float left = center - template.destination.width - offset;
    const float right = center + offset;

    float totalHeight = 3 * template.destination.height + 2 * offset;
    float startY = (GAME_HEIGHT - totalHeight) / 2.0f;

    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode2D(camera);
        drawBackground(bg);

        for(int i = 0; i < count; ++i) {
            Button bt = template;

            int row = i % 3;

            if(i >= 3){
                bt.destination.x = left;
            }
            else {
                bt.destination.x = right;
            }

            bt.destination.y = startY + row * (template.destination.height + offset);

            drawButton(bt);
        }

    EndMode2D();
    EndDrawing();
}

int main(void){

    GameManager game_manager = {0};
    game_manager.settings.setting_file = fopen(SETTINGS_FILE, "r");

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

    update_settings_from_file(game_manager.settings, definitions);
    init_settings_change(game_manager);
    init_assets(assets);
    Background background = {0};
    init_background(&background, &asset_manager.background);

    const float centerX = (GAME_WIDTH - destWidth) / 2.0f;
    const float menuStartY = (GAME_HEIGHT - (destHeight * 2 + 40.0f)) / 2.0f;

    const float emptyWidth = 427;
    const float emptyHeight = 190;



Button buttons[BUTTON_COUNT] = {
    {
        BUTTON_BACK,
        &asset_manager.button_sprite,
        {197, 1190, srcWidth, srcHeight},
        {401, 1190, srcWidth, srcHeight},
        {40, 40, destWidth / 2, destHeight / 2},
        false
    },
    {
        BUTTON_PLAY,
        &asset_manager.button_sprite,
        {197, 972, srcWidth, srcHeight},
        {401, 972, srcWidth, srcHeight},
        {centerX - 40.0f, menuStartY + 40.0f, destWidth, destHeight},
        false
    },
    {
        BUTTON_SETTINGS,
        &asset_manager.button_sprite,
        {3093, 319, srcWidth, srcHeight},
        {3297, 319, srcWidth, srcHeight},
        {centerX + destWidth + 40.0f, menuStartY + 40.0f, destWidth, destHeight},
        false
    },
    {
        BUTTON_EMPTY,
        &asset_manager.button_sprite,
        {172, 433, emptyWidth, emptyHeight},
        {629, 433, emptyWidth, emptyHeight},
        {centerX, menuStartY , emptyWidth, emptyHeight},
        false
    }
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
            draw_settings(&background, buttons, camera);
            break;
        default:
            
            break;
        }


        
    }
    unload_assets(assets);
    CloseWindow();
    
    

    return 0;
}