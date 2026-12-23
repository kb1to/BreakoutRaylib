#pragma  once
#include "settings.h"
#include "asset_manager.h"
#include <raylib.h>

typedef enum{
    GREEN_b,
    YELLOW_b,
    ORANGE_b,
    RED_b,
}BRICK_COLOR;



typedef struct{
    Texture2D* texture;
    Texture2D* texture_crack;
    BRICK_COLOR color;
    Rectangle src;
    Rectangle dst;
    bool cracked;
    bool done;
}Brick;

typedef struct{
    Brick** list;
    size_t count;
    int rows;
    int cols;
    int top_space;
}BricksList;


void init_bricks(BricksList* list, AssetManager* am);

void drawBricks(BricksList*list, Background*bg, Camera2D*camera);