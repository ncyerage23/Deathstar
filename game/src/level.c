/*
 * Death Star -- level stuff
 * 
 * moving the weird level stuff ova here
*/

#include "deathstar.h"
#include "object.h"
#include "enemy.h"
#include <stdio.h>
#include <string.h>

level_control lvl_ctrl;

void level_init()
{
    lvl_ctrl.current_level = -1;

    lvl_ctrl.arr[0] = (level) {
        .w = 16,
        .h = 16,
        .room_path = "assets/maps/map_0.txt",
        .ent_path = "assets/entities/ent_0.txt",
        .level_update = level_zero_update
    };

    lvl_ctrl.arr[1] = (level) {
        .w = 16,
        .h = 16,
        .room_path = "assets/maps/map_1.txt",
        .ent_path = "assets/entities/ent_1.txt",
        .level_update = level_one_update
    };

    lvl_ctrl.arr[2] = (level) {
        .w = 16,
        .h = 16,
        .room_path = "assets/maps/map_2.txt",
        .ent_path = "assets/entities/ent_2.txt",
        .level_update = level_two_update
    };

    lvl_ctrl.arr[3] = (level) {
        .w = 16,
        .h = 16,
        .room_path = "assets/maps/map_end.txt",
        .ent_path = "assets/entities/ent_end.txt",
        .level_update = level_end_update
    };

    lvl_ctrl.arr[4] = (level) {
        .w = 16,
        .h = 16,
        .room_path = "assets/maps/map_spikes.txt",
        .ent_path = "assets/entities/ent_spikes.txt",
        .level_update = level_spikes_update
    };

    lvl_ctrl.arr[5] = (level) {
        .w = 32,
        .h = 16,
        .room_path = "assets/maps/map_scroll.txt",
        .ent_path = "assets/entities/ent_scroll.txt",
        .level_update = level_scroll_update
    };

    lvl_ctrl.arr[6] = (level) {
        .w = 16,
        .h = 16,
        .room_path = "",
        .ent_path = "assets/entities/ent_gate.txt",
        .level_update = level_gate_update
    };

    lvl_ctrl.n = 7;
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

    cam.x = 0;
    cam.y = 0;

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
    cam.x = 0;
    cam.y = 0;
    load_ents(lvl_ctrl.arr[lvl_ctrl.current_level].ent_path);
}


void level_update()
{
    lvl_ctrl.arr[lvl_ctrl.current_level].level_update();
}