#include "playing.h"
#include "background.h"
#include "ball.h"
#include "bricks.h"
#include "game_manager.h"
#include "paddle.h"
#include <math.h>
#include <raylib.h>
#include <stdio.h>
#include "settings.h"

void draw_playing(Camera2D* camera, Background*background, Ball_List *bl, Paddle*paddle, BricksList*list, GameManager*gm){
    BeginDrawing();

    ClearBackground(RAYWHITE);

    BeginMode2D(*camera);

    drawBackground(background);

    drawBricks(list, background, camera);  

    for(int i = 0; i < bl->count; ++i){
        drawBall(bl->list[i]);
    }

    drawPaddle(paddle);

    char actual_score[36]="";
    char high_score[36]="";
    sprintf(actual_score, "score: %d", gm->actual_score);
    sprintf(high_score, "highest score: %d", gm->high_score);
    DrawText(actual_score, 30, 25, 18, WHITE);
    DrawText(high_score, GAME_WIDTH-200, 25, 18, WHITE);
    EndMode2D();

    EndDrawing();
}

void check_click_prepare(Button*button, Camera2D*camera, GameManager*gm){
    if(check_hover(button, *camera) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        gm->state = PLAYING;
    }
}

void draw_prepare(Camera2D* camera, Background*background, Button* button, GameManager* gm){
    Button ready = *button;
    ready.destination.x += 180;
    ready.hovered = false;
    ready.destination.y -= 130;


    Button back = *button;
    back.destination.x += 180;
    back.destination.y += 135;
    back.hovered = false;
    


    BeginDrawing();

    ClearBackground(RAYWHITE);

    BeginMode2D(*camera);

    drawBackground(background);


    check_hover(&ready, *camera);
    check_hover(&back, *camera);
    DrawText("Back?", button->destination.x, back.destination.y + 65, 28, WHITE);
    DrawText("Ready?", button->destination.x, ready.destination.y + 65, 28, WHITE);
    check_click_prepare(&ready, camera, gm);
    drawButton(ready);
    check_back(&back, *camera, gm);
    drawButton(back);

    EndMode2D();

    EndDrawing();
}

void get_input(GameManager*gm, Camera2D* camera, Background*bg){
    float currentTime = GetTime();
    float endTime = currentTime + 3.0;
    while(!gm->game_playing)
    {
        currentTime = GetTime();
        int remainingTime = ceil(endTime - currentTime);
        char row[3] = "";
        sprintf(row, "%d", remainingTime);
        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode2D(*camera);
        drawBackground(bg);
        DrawText(row, (GAME_WIDTH/2)-30, (GAME_HEIGHT/2)-30, 30, WHITE);
        EndMode2D();
        EndDrawing();
        if(remainingTime <= 0.0){
            gm->game_playing = true;
        }
    }
}

