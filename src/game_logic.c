#include "game_logic.h"
#include "game_manager.h"
#include "raymath.h"
#include <math.h>
#include <raylib.h>
#include <stdio.h>
#include "borders.h"

void process_input(Paddle* paddle, float DT){
     float max_frame = 0.07;
            if(DT > max_frame){
                DT = max_frame;
            }
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
       
        paddle->d_rect.x -= DT*paddle->paddle_speed*500;
        

    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        paddle->d_rect.x += DT*paddle->paddle_speed*500;
  
    }
     if(paddle->d_rect.x <= 0){
            paddle->d_rect.x = 0;
        }
    if(paddle->d_rect.x + paddle->d_rect.width >= GAME_WIDTH){
            paddle->d_rect.x = GAME_WIDTH - paddle->d_rect.width;
        }

}

Vector2 get_normalized(Ball*ball,Rectangle rectangle){
    Vector2 normalized = {0,0};
    normalized.x = ((ball->d_rect.x + (ball->d_rect.width/2)) - (rectangle.x + rectangle.width/2)) / (rectangle.width/2);
    normalized.y = ((ball->d_rect.y + (ball->d_rect.height/2)) - (rectangle.y + rectangle.height/2)) / (rectangle.height/2);
    Vector2 result = Vector2Normalize(normalized);
    return  result;
}


void ball_gravity(Ball_List*list, float DT){
    for(int i = 0; i < list->count; ++i){
        if(!list->list[i]->active){
            continue;
        }
        else{
        }
        Ball*ball = list->list[i];
        for(Border border = 0; border < COUNT; ++border){
            if(CheckCollisionRecs(ball->d_rect, borders[border])){
                if(border == BOTTOM){
                    ball->active = false;
                    ball->velocity = (Vector2){0,0};
                    ball->d_rect.y += 1000;
                }
                if(Vector2DotProduct(normals[border], ball->velocity) < 0){
                    const float offset = 1.0f;
                    ball->rotation = normals[border];
                    ball->d_rect.x += normals[border].x*offset;
                    ball->d_rect.y += normals[border].y*offset;
                    ball->velocity = Vector2Reflect(ball->velocity, ball->rotation);
                    ball->velocity = clamp_to_min(ball->velocity, 0.35f);
                    
                }
            }
      
        }
            float max_frame = 0.07;
            if(DT > max_frame){
                DT = max_frame;
            }
            ball->d_rect.x += ball->velocity.x * DT*ball->ball_speed;
            ball->d_rect.y += ball->velocity.y * DT*ball->ball_speed;
            
      
    }
    
}

int get_active_balls(Ball_List* list, int*ball_count){
    *ball_count = 0;
    for(int i = 0; i < list->count; ++i){
        if(list->list[i]->active){
            *ball_count += 1;
        }
    }
    return *ball_count;
}


void init_ball_list(Ball_List*balls, AssetManager* am, GameManager*gm, Paddle*p){
 
    if(balls->list == NULL){
        balls->list = (Ball**)calloc(gm->settings.game.ball_count,sizeof(Ball*));
    }
    else 
    {
        for(int i = 0; i < balls->count; ++i){
            free(balls->list[i]);
        }
        balls->list = (Ball**)realloc(balls->list, gm->settings.game.ball_count*sizeof(Ball*));
    }
    balls->count = gm->settings.game.ball_count;
    for(int i = 0; i < balls->count; ++i){
        Ball* ball = (Ball*)calloc(1, sizeof(Ball));
        init_ball(ball, am, &gm->settings, p);
        ball->d_rect.x += i * 40;
        balls->list[i] = ball;
        gm->balls = true;
    }
}

void check_paddle_collision(Ball_List* list, Paddle* paddle){
        for(int i = 0; i < list->count; ++i){
            if(!list->list[i]->active)
            {
                continue;
            }
            Ball*ball = list->list[i];
            if(CheckCollisionRecs(ball->d_rect, paddle->d_rect)){
                Vector2 pad = get_normalized(ball, paddle->d_rect);
                    if(Vector2DotProduct(ball->velocity,pad) < 0){
                        const float offset = 1.0f;
                        ball->rotation = pad;
                        ball->d_rect.x += pad.x*offset;
                        ball->d_rect.y += pad.y*offset;
                        ball->velocity = Vector2Reflect(ball->velocity, ball->rotation);
                        ball->velocity = clamp_to_min(ball->velocity, 0.35f);
                    }
            }
      
    }
}


void draw_end(Camera2D* cam, Background*bg, GameManager*gm){
    char act_score[64]="";
    char high_score[64]="";
    sprintf(act_score, "score: %d", gm->actual_score);
    sprintf(high_score, "  best score: %d", gm->high_score);
    BeginDrawing();
    ClearBackground(RAYWHITE);
    BeginMode2D(*cam);
    drawBackground(bg);
    DrawText("GAME OVER!", (GAME_WIDTH/2)-40, (GAME_HEIGHT/2)-40, 28, WHITE);
    DrawText(act_score, (GAME_WIDTH/2)-160, (GAME_HEIGHT/2)+20, 28, WHITE);
    DrawText(high_score, (GAME_WIDTH/2)+20, (GAME_HEIGHT/2)+20, 28, WHITE);
    EndMode2D();
    EndDrawing();
}

void check_brick_collision(BricksList* bricks, Ball_List* balls, GameManager*gm) {
     for(int ball = 0; ball < balls->count; ++ball){
        Ball* ball_a = balls->list[ball];
        if(!ball_a->active){
            continue;
        }
        for(int brick = 0; brick < bricks->count; ++brick){
            Brick* brick_a = bricks->list[brick];
            if(brick_a->done){
                continue;
            }
            if(CheckCollisionRecs(ball_a->d_rect, brick_a->dst)){
                Vector2 norm = get_normalized(ball_a,brick_a->dst);
                if(Vector2DotProduct(ball_a->velocity, norm) < 0){
                    if(brick_a->cracked)
                    {
                        brick_a->done = true;
                        brick_a->cracked = false;
                        gm->actual_score += 5;
                    }
                    else
                    {
                        brick_a->cracked = true;
                        gm->actual_score += 10;
                        gm->bricks_cracked += 1;
                    }
                    const float offset = 1.0f;
                    ball_a->rotation = norm;
                    ball_a->d_rect.x += norm.x*offset;
                    ball_a->d_rect.y += norm.y*offset;
                    ball_a->velocity = Vector2Reflect(ball_a->velocity, ball_a->rotation);
                }
            }
        }
     }
}

void rewrite_score_file(GameManager*gm){
    FILE* file = fopen("highscore.txt.tmp", "w");
    char toprint[16]="";
    sprintf(toprint, "%d", gm->high_score);
    fprintf(file, "%s", toprint);
    fclose(file);
    rename("./highscore.txt.tmp", "./highscore.txt");
}

void load_score_from_file(GameManager*gm){
    char row[16]="";
    FILE * file = fopen("./highscore.txt", "r");
    fgets(row, 16, file);
    fclose(file);
    gm->high_score = atoi(row);
}

Vector2 clamp_to_min(Vector2 v, float minimal_ratio){
    float speed = Vector2Length(v);
    
    float minimal_y = speed*minimal_ratio;
    float direction_y = 0;
    float direction_x = 0;
    if(fabs(v.y) < minimal_y){
        if(v.y > 0){
            direction_y = 1;
        }
        else{
            direction_y = -1;
        }
        if(v.x > 0){
            direction_x = 1;
        }
        else{
            direction_x = -1;
        }
        v.y = direction_y*minimal_y;
        v = Vector2Scale(Vector2Normalize(v), speed);
    }
    return v;

}