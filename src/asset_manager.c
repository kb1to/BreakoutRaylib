#include "asset_manager.h"

void init_assets(Asset_Definiton assets[12]){
        for(int asset = 0; asset < 12; ++asset){
            char path[BUFFER]="";
            snprintf(path,BUFFER,"%s%s%s",MEDIA_FOLDER, assets[asset].name, FONT);
            *assets[asset].target = LoadTexture(path);
        }
}

void unload_assets(Asset_Definiton assets[12]){
    for(int asset = 0; asset < 12; ++asset){
        UnloadTexture(*assets[asset].target);
    }
}
