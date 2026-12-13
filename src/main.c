#include "parser.h"
#include "background.h"
#include <math.h>

typedef enum {
    BUTTON_BACK,
    BUTTON_PLAY,
    BUTTON_SETTINGS,
    BUTTON_EMPTY,
    BUTTON_COUNT
} ButtonType;

typedef struct {
    ButtonType type;
    Texture2D *texture;
    Rectangle source_normal;
    Rectangle source_hover;
    Rectangle destination;
    bool hovered;
} Button;


void drawButton(Button button){
    if(button.hovered){
        DrawTexturePro(*button.texture, button.source_hover, button.destination, (Vector2){0,0}, 0.0, WHITE);
    }
    else{
        DrawTexturePro(*button.texture, button.source_normal, button.destination, (Vector2){0,0}, 0.0, WHITE);
    }
}

void draw_menu(Background *background, Camera2D *camera,
               Button buttons[BUTTON_COUNT])
{
    BeginDrawing();

    ClearBackground(RAYWHITE);

    BeginMode2D(*camera);

    drawBackground(background);
    drawButton(buttons[BUTTON_PLAY]);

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
        {"button_sprite",&asset_manager.button_sprite},
    };



const float srcWidth = 792.0f;
const float srcHeight = 296.0f;

const float destWidth = 396.0f;
const float destHeight = 148.0f;

    update_settings_from_file(game_manager.settings, definitions);
    init_settings_change(game_manager);
    init_assets(assets);
    Background background = {0};
    init_background(&background, &asset_manager.background);

   const float centerX = (GAME_WIDTH - destWidth) / 2.0f;
const float menuStartY = (GAME_HEIGHT - (destHeight * 2 + 40.0f)) / 2.0f;

Button buttons[BUTTON_COUNT] = {
    {
        BUTTON_BACK,
        &asset_manager.button_sprite,
        {480, 104, srcWidth, srcHeight},
        {1416, 104, srcWidth, srcHeight},
        {40, 40, 198, 74},
        false
    },
    {
        BUTTON_PLAY,
        &asset_manager.button_sprite,
        {480, 440, srcWidth, srcHeight},
        {1416, 440, srcWidth, srcHeight},
        {centerX, menuStartY, destWidth, destHeight},
        false
    },
    {
        BUTTON_SETTINGS,
        &asset_manager.button_sprite,
        {480, 778, srcWidth, srcHeight},
        {1416, 778, srcWidth, srcHeight},
        {centerX, menuStartY + destHeight + 40.0f, destWidth, destHeight},
        false
    },
    {
        BUTTON_EMPTY,
        &asset_manager.button_sprite,
        {480, 1114, srcWidth, srcHeight},
        {1416, 1114, srcWidth, srcHeight},
        {centerX, menuStartY + 2 * (destHeight + 40.0f), destWidth, destHeight},
        false
    }
};

    game_manager.state = MENU;

    while(!WindowShouldClose()){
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
            draw_menu(&background, &camera, buttons);
            break;
        
        default:
            break;
        }


        
    }
    unload_assets(assets);
    CloseWindow();
    
    

    return 0;
}