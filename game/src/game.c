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

bool debug = false;



void level_zero_update()
{
    int obj_collide = objlist_checkCollision();

    if (!has_key && obj_collide == 0) {
        has_key = true;
        objlist_setShown(0, false);
    }
    
    if (obj_collide == 1 && buttonp(DS_C) && has_key) load_level(1);
}

void level_one_update()
{
    int obj_collide = objlist_checkCollision();
    if (obj_collide == 0 && buttonp(DS_C)) load_level(4);
}

void level_two_update()
{
    int obj_collide = objlist_checkCollision();
    if (!has_key && obj_collide == 0) {
        has_key = true;
        objlist_setShown(0, false);
    }

    if (obj_collide == 1 && buttonp(DS_C) && has_key) load_level(3);
}

void level_three_update()
{
    int obj_collide = objlist_checkCollision();
    if (!has_coin && obj_collide == 0) {
        has_coin = true;
        quit();
    }
}

void level_spikes_update()
{
    int obj_collide = objlist_checkCollision();
    if (obj_collide == 0 && buttonp(DS_C)) load_level(2);
}


void game_init()
{
    player_init();

    has_key = false;
    has_coin = false;

    level_init();
    load_level(0);
}


void game_update()
{
    player_update();
    enlist_update();

    int en_collide = enlist_checkCollision();
    if (en_collide != -1) quit();

    level_update();
    
}


void game_draw()
{
    layer(LAYER_LEVEL);
    map();

    layer(LAYER_SPRITE);
    enlist_draw();
    objlist_draw();

    player_draw();

    if (debug) {
        layer(LAYER_FOREGROUND);
        debug_view();
    }
}