#pragma  once
#include "ball.h"
#include "game_manager.h"

void process_input(Paddle* paddle, float DT);

Vector2 get_normalized(Ball*ball,Rectangle rectangle);


void ball_gravity(Ball_List*list, float DT);

int get_active_balls(Ball_List* list, int*ball_count);


void init_ball_list(Ball_List*balls, AssetManager* am, GameManager*gm, Paddle*p);

void check_paddle_collision(Ball_List* list, Paddle* paddle);

void draw_end(Camera2D* cam, Background*bg, GameManager*gm);

void check_brick_collision(BricksList* bricks, Ball_List* balls, GameManager*gm);
void rewrite_score_file(GameManager*gm);

void load_score_from_file(GameManager*gm);

Vector2 clamp_to_min(Vector2 v, float minimal_ratio);