#include "bricks.h"

void init_bricks(BricksList* list, AssetManager* am) {
    int gap = 5;
    int width = (GAME_WIDTH - 40 - gap * (list->cols - 1))/ list->cols;

    int availableHeight = GAME_HEIGHT / 2 - list->top_space;
    int height = (availableHeight - gap * (list->rows - 1))/ list->rows;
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
    for(int i = 0; i < list->count; ++i)
    {
        if(!list->list[i]->done){
            if(list->list[i]->cracked){
                DrawTexturePro(*list->list[i]->texture_crack, list->list[i]->src, list->list[i]->dst, (Vector2){0,0}, 0, RAYWHITE);
            }
            else{
                DrawTexturePro(*list->list[i]->texture, list->list[i]->src, list->list[i]->dst, (Vector2){0,0}, 0, RAYWHITE);
            }
        }
        else{
            continue;
        }
    }

}
