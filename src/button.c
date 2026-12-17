#include "button.h"


bool check_hover(Button* button, Camera2D camera){
    Vector2 mouse = GetMousePosition();
    mouse = GetScreenToWorld2D(mouse, camera);
    if(CheckCollisionPointRec(mouse, button->destination)){
        button->hovered = true;
        return true;
    }
    button->hovered = false;
    return false;
}


void drawButton(Button button){
    if(button.hovered){
        DrawTexturePro(*button.texture, button.source_hover, button.destination, (Vector2){0,0}, 0.0, WHITE);
    }
    else{
        DrawTexturePro(*button.texture, button.source_normal, button.destination, (Vector2){0,0}, 0.0, WHITE);
    }
}

