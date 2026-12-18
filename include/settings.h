#pragma once
#include "menu.h"

void generate_text_button(Button* button, Settings* settings, int iterator);

void generate_settings_file(Settings* settings);

void check_click_settings(Button* button, Camera2D camera, int iterator, Settings* settings);



void check_done(Button*button, Camera2D camera, Settings* settings, Setting_Definition*definitions, GameManager*gm);

void check_back(Button*button, Camera2D camera, GameManager*gm);


void draw_settings(Background* bg, Button buttons[6], Camera2D camera, Settings* settings,
                   Button* button, Setting_Definition* definitions, GameManager* gm);