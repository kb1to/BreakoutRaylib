

#pragma once
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>


#define BUFFER 256
#define SETTINGS_FILE "./settings.ini"
#define BRICKS_FILE "./blocks.ini"


typedef enum{
    SETTING_INT,
    SETTING_BOOL,
}SETTING_TYPE;


typedef struct {
    int width;
    int height;
    bool full_screen;
    bool vsync;
} Window;

typedef struct {
    unsigned int ball_count;
    unsigned int ball_speed;
    unsigned int paddle_speed;
} GameSetting;

typedef struct {
    Window window;
    GameSetting game;
    FILE* setting_file;
} Settings;


typedef struct{
    char value[BUFFER];
    SETTING_TYPE type;
    void* target;  
}Setting_Definition;

int get_last_before_null(char*row);

void remove_newline(char*row);

bool parse(char**key, char**value, char*row);

void update_settings_from_file(FILE*input_file, Setting_Definition* definitions);

