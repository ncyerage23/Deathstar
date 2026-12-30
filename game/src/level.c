/*
 * Death Star -- level stuff
 * 
 * moving the weird level stuff ova here
*/

#include "deathstar.h"
#include "level.h"
#include "camera.h"
#include "player.h"
#include "object.h"
#include "enemy.h"
#include <stdio.h>
#include <string.h>

level_control lvl_ctrl;

void level_init()
{
    lvl_ctrl.current_level = -1;

    lvl_ctrl.arr[0] = (level) {
        .id = 0,
        .w = 16,
        .h = 16,
        .cx = 0,
        .cy = 0,
        .ent_path = "assets/entities/ent_0.txt",
        .level_update = level_zero_update
    };

    lvl_ctrl.arr[1] = (level) {
        .id = 1,
        .w = 16,
        .h = 16,
        .cx = 0,
        .cy = 0,
        .ent_path = "assets/entities/ent_1.txt",
        .level_update = level_one_update
    };

    lvl_ctrl.arr[2] = (level) {
        .id = 2,
        .w = 16,
        .h = 16,
        .cx = 0,
        .cy = 0,
        .ent_path = "assets/entities/ent_2.txt",
        .level_update = level_two_update
    };

    lvl_ctrl.arr[3] = (level) {
        .id = 3,
        .w = 16,
        .h = 16,
        .cx = 0,
        .cy = 0,
        .ent_path = "assets/entities/ent_end.txt",
        .level_update = level_end_update
    };

    lvl_ctrl.arr[4] = (level) {
        .id = 4,
        .w = 16,
        .h = 16,
        .cx = 0,
        .cy = 0,
        .ent_path = "assets/entities/ent_spikes.txt",
        .level_update = level_spikes_update
    };

    lvl_ctrl.arr[5] = (level) {
        .id = 5,
        .w = 32,
        .h = 16,
        .cx = 0,
        .cy = 0,
        .ent_path = "assets/entities/ent_scroll.txt",
        .level_update = level_scroll_update
    };

    lvl_ctrl.arr[6] = (level) {
        .id = 6,
        .w = 16,
        .h = 16,
        .cx = 0,
        .cy = 0,
        .ent_path = "assets/entities/ent_gate.txt",
        .level_update = level_gate_update
    };

    lvl_ctrl.arr[7] = (level) {
        .id = 7,
        .w = 16,
        .h = 24,
        .cx = 0,
        .cy = 64,
        .ent_path = "assets/entities/ent_tower.txt",
        .level_update = level_tower_update
    };

    lvl_ctrl.arr[8] = (level) {
        .id = 8,
        .w = 32,
        .h = 32,
        .cx = 0,
        .cy = 0,
        .ent_path = "assets/entities/ent_test.txt",
        .level_update = NULL
    };

    lvl_ctrl.n = 9;
}


void load_ents(const char* path)
{
    FILE* f = fopen(path, "r");
    if (!f) return;

    char line[256];
    char type[16];

    while (fgets(line, sizeof(line), f)) {
        if (sscanf(line, "%15s", type) != 1)
            continue;
        
        if (strcmp(type, "OBJ") == 0) {
            char obj_type[16];
            int x, y, shown;

            if (sscanf(line, "%*s %15s %d %d %d", obj_type, &x, &y, &shown) == 4) {
                ObjectType objt;
                if (strcmp(obj_type, "KEY") == 0) objt = KEY;
                else if (strcmp(obj_type, "DOOR") == 0) objt = DOOR;
                else objt = COIN;

                spawn_object(objt, x, y, shown);
            }
        }

        else if (strcmp(type, "ENEMY") == 0) {
            int x, y, right;
            if (sscanf(line, "%*s %d %d %d", &x, &y, &right) == 3) {
                spawn_enemy(x, y, right);
            }
        }

        else if (strcmp(type, "P") == 0) {
            int x, y, right;
            if (sscanf(line, "%*s %d %d %d", &x, &y, &right) == 3) {
                p.x = x;
                p.y = y;
                p.right = right;
            }
        }
    }
}


void load_level(int n)
{
    if (n >= lvl_ctrl.n) return;
    enlist_clear();
    objlist_clear();

    cam.x = lvl_ctrl.arr[n].cx;
    cam.y = lvl_ctrl.arr[n].cy;

    has_key = false;
    has_coin = false;
    lvl_ctrl.current_level = n;

    set_room(n);
    load_ents(lvl_ctrl.arr[n].ent_path);
}


void reset_level()
{
    enlist_clear();
    objlist_clear();
    has_key = false;
    has_coin = false;
    cam.x = lvl_ctrl.arr[lvl_ctrl.current_level].cx;
    cam.y = lvl_ctrl.arr[lvl_ctrl.current_level].cy;
    load_ents(lvl_ctrl.arr[lvl_ctrl.current_level].ent_path);
}


void level_update()
{
    void (*update_function)(void) = lvl_ctrl.arr[lvl_ctrl.current_level].level_update;
    if (update_function != NULL) update_function();
}