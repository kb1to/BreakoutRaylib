#include "asset_manager.h"
#include <stdio.h>

#define BUFFER 128

void init_assets(Asset_Definiton assets[13]){
        for(int asset = 0; asset < 13; ++asset){
            char path[BUFFER]="";
            snprintf(path,BUFFER,"%s%s%s",MEDIA_FOLDER, assets[asset].name, FONT);
            *assets[asset].target = LoadTexture(path);
        }
}

void unload_assets(Asset_Definiton assets[13]){
    for(int asset = 0; asset < 13; ++asset){
        UnloadTexture(*assets[asset].target);
    }
}
