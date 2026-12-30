#include "deathstar.h"
#include "object.h"
#include "level.h"

void level_zero_update()
{
    int obj_collide = objlist_checkCollision();

    if (!has_key && obj_collide == 0) {
        has_key = true;
        objlist_setShown(0, false);
    }
    
    if (obj_collide == 1 && buttonp(DS_C) && has_key) load_level(4);
}


void level_one_update()
{
    int obj_collide = objlist_checkCollision();
    if (obj_collide == 0 && buttonp(DS_C)) load_level(2);
}


void level_two_update()
{
    int obj_collide = objlist_checkCollision();
    if (!has_key && obj_collide == 0) {
        has_key = true;
        objlist_setShown(0, false);
    }

    if (obj_collide == 1 && buttonp(DS_C) && has_key) load_level(5);
}


void level_end_update()
{
    int obj_collide = objlist_checkCollision();
    if (!has_coin && obj_collide == 0) {
        has_coin = true;
        current_gm = WIN;
    }
}


void level_spikes_update()
{
    int obj_collide = objlist_checkCollision();
    if (obj_collide == 0 && buttonp(DS_C)) load_level(1);
}


void level_scroll_update()
{
    int obj_collide = objlist_checkCollision();
    if (has_key && obj_collide == 0 && buttonp(DS_C)) load_level(7);
    if (!has_key && obj_collide == 1) {
        has_key = true;
        objlist_setShown(1, false);
    }
}


void level_gate_update()
{
    if (buttonp(DS_C)) load_level(0);
}


void level_tower_update()
{
    int obj_collide = objlist_checkCollision();
    if (!has_key && obj_collide == 1) {
        has_key = true;
        objlist_setShown(1, false);
    }

    if (has_key && obj_collide == 0 && buttonp(DS_C)) load_level(3);
}