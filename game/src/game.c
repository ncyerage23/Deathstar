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


void change_level(int newLevel)
{
    enlist_clear();
    objlist_clear();
    current_level = newLevel;
    load_map(level_list[current_level].filename);
    level_list[newLevel].level_init();
}


void level_zero_init()
{
    spawn_object(KEY, 16, 80, true);
    spawn_object(DOOR, 112, 104, true);
    p.x = 0;
    p.y = 104;
    p.right = true;
    has_key = false;
}

void level_zero_update()
{
    int obj_collide = objlist_checkCollision();

    if (!has_key && obj_collide == 0) {
        has_key = true;
        objlist_setShown(0, false);
    }
    
    if (obj_collide == 1 && buttonp(DS_C) && has_key) load_level(1);
}


void level_one_init()
{
    spawn_enemy(8, 64, true);
    spawn_enemy(80, 80, true);

    spawn_object(DOOR, 88, 32, true);
    p.x = 0;
    p.y = 112;
}

void level_one_update()
{
    int obj_collide = objlist_checkCollision();
    if (obj_collide == 0 && buttonp(DS_C)) load_level(4);
}


void level_two_init()
{
    spawn_enemy(16, 64, true);
    spawn_enemy(16, 24, true);

    spawn_object(KEY, 88, 0, true);
    spawn_object(DOOR, 112, 104, true);

    p.x = 0;
    p.y = 112;
    has_key = false;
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


void level_three_init()
{
    p.x = 0;
    p.y = 112;
    spawn_object(COIN, 88, 64, true);
}

void level_three_update()
{
    int obj_collide = objlist_checkCollision();
    if (!has_coin && obj_collide == 0) {
        has_coin = true;
        quit();
    }
}


void level_spikes_init()
{
    spawn_object(DOOR, 112, 104, true);
    spawn_enemy(48, 88, true);

    p.x = 0;
    p.y = 104;
    p.right = true;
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