#pragma once
#include "button.h"
#include "background.h"
#include "asset_manager.h"

void menu_check_click(Button buttons[BUTTON_COUNT], GameManager* gm, Camera2D camera);


void draw_menu(Background *background, Camera2D *camera, Button buttons[BUTTON_COUNT],AssetManager*am);
