#include "parser.h"

#define BUFFER 256
#define SETTINGS_FILE "./settings.ini"


int get_last_before_null(char*row){
    return (strlen(row) - 1);
}

void remove_newline(char*row){
    if(row[get_last_before_null(row)] == '\n'){
        row[get_last_before_null(row)] = 0;
    }
}

bool parse(char**key, char**value, char*row){
    char *equals = strchr(row, '=');
    *key = row;
    *value = equals + 2;
    *equals = 0;

    if((*key)[get_last_before_null(*key)] == ' '){
        (*key)[get_last_before_null(*key)] = 0;
    }
    
    while (**value == ' ')
        (*value) += 1;
    return true;
}

void update_settings_from_file(Settings settings, Setting_Definition definitions[7]){
    char line[BUFFER] = "";
    while(fgets(line,BUFFER,settings.setting_file)){
        remove_newline(line);
        char *left = NULL;
        char *right = NULL;
        parse(&left, &right, line);
        for(int setting = 0; setting < 7; ++setting){
            if(!(strcmp(left, definitions[setting].value))){
                switch(definitions[setting].type){
                    case SETTING_INT:
                    {
                       *(int*)definitions[setting].target = atoi(right);
                       break;
                    }
                    case SETTING_BOOL:
                        if(!strcmp(right,"true"))
                        {
                            *(bool*)definitions[setting].target = true;
                        }
                        else{
                            *(bool*)definitions[setting].target = false;
                        }
                        break;
                }
            }
        }
        
    }
}

