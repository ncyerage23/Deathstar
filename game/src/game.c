/*
 * Death Star -- main? idk
 * 
*/

#include "ds_engine.h"
#include "deathstar.h"
#include "object.h"
#include "enemy.h"


bool has_key, has_coin;
int current_level;
level level_list[5];

bool debug = true;

GameMode current_gm;



void game_init()
{
    player_init();

    has_key = false;
    has_coin = false;

    level_init();
    
    current_gm = START;
}


void game_update()
{
    if (current_gm == PLAY) {
        player_update();
        enlist_update();

        int en_collide = enlist_checkCollision();
        if (en_collide != -1) {
            current_gm = LOSE;
            return;
        }

        level_update();

        if (buttonp(DS_ESCAPE)) current_gm = PAUSE;
    }

    else if (current_gm == PAUSE) {
        if (buttonp(DS_X)) current_gm = PLAY;
        else if (buttonp(DS_ESCAPE)) current_gm = START;
    }

    else if (current_gm == START) {
        if (buttonp(DS_X) || buttonp(DS_C)) {
            current_gm = PLAY;
            load_level(0);
        }

        else if (buttonp(DS_ESCAPE)) quit();
    }

    else if (current_gm == WIN || current_gm == LOSE) {
        if (buttonp(DS_ESCAPE)) quit();
        else if (buttonp(DS_X) || buttonp(DS_C)) current_gm = START;
    }
    
}


void level_draw_test()
{
    if (lvl_ctrl.current_level != 5) {
        map();
        return;
    }

    map2(4, 0);     // works!
}


void game_draw()
{   
    if (current_gm == PLAY) {
        layer(LAYER_BACKGROUND);
        splash(0, 0, 0);

        layer(LAYER_LEVEL);

        level_draw_test();

        layer(LAYER_SPRITE);
        enlist_draw();
        objlist_draw();

        player_draw();

        if (debug) {
            layer(LAYER_FOREGROUND);
            debug_view();
        }
    }

    else if (current_gm == START) {
        layer(LAYER_BACKGROUND);
        splash(1, 0, 0);
    }

    else if (current_gm == WIN) {
        layer(LAYER_BACKGROUND);
        splash(2, 0, 0);
    }

    else if (current_gm == LOSE) {
        layer(LAYER_BACKGROUND);
        splash(3, 0, 0);
    }

    else if (current_gm == PAUSE) {
        layer(LAYER_BACKGROUND);
        splash(0, 0, 0);

        layer(LAYER_LEVEL);
        map();

        layer(LAYER_SPRITE);
        enlist_draw();
        objlist_draw();

        player_draw();

        layer(LAYER_FOREGROUND);
        splash(4, 32, 48);
    }
}