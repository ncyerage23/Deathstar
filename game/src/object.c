/*
 * Death Star -- object/object_list code 
 * 
 * Keys, doors, and the coin. Any immobile object drawn that isn't
 * a part of the map. This bit is iffy, but yeah.
 */


#include "deathstar.h"
#include "object.h"
#include "camera.h"
#include "player.h"

object_list obj_list;

void objlist_draw()
{
    for (int i = 0; i < obj_list.n; i++) {
        if (obj_list.arr[i].shown) {
            int ox = obj_list.arr[i].x - cam.x;
            int oy = obj_list.arr[i].y - cam.y;
            if (ox < 0 || oy < 0 || ox >= SCREEN_WIDTH || oy >= SCREEN_HEIGHT) continue;
            tile(obj_list.arr[i].tile, ox, oy);
        }
    }
}


void objlist_clear()
{
    obj_list.n = 0;
}

int spawn_object(ObjectType type, int x, int y, bool shown)     // returns object ID. 
{
    if (obj_list.n >= MAX_OBJECTS-1) return -1;
    int out_tile = (type == DOOR) ? 5 : (type == KEY) ? 8 : 2;
    int out_n = obj_list.n;
    obj_list.n++;

    obj_list.arr[out_n] = (object){
        .id = out_n,
        .obj_type = type,
        .tile = out_tile,
        .shown = shown,
        .x = x,
        .y = y,
        .w = 8,
        .h = 8
    };

    return out_n;
}


void objlist_setShown(int obj_id, bool shown)
{
    if (obj_id >= obj_list.n) return;
    obj_list.arr[obj_id].shown = shown;
}


object* objlist_get(int obj_id)
{
    if (obj_id >= obj_list.n) return NULL;
    return &obj_list.arr[obj_id];
}


int objlist_checkCollision()
{
    for (int i = 0; i < obj_list.n; i++) {
        object o = obj_list.arr[i];
        
        int ox1, oy1, ox2, oy2;
        int px1, py1, px2, py2;

        ox1 = o.x;              oy1 = o.y;
        ox2 = o.x + o.w - 1;    oy2 = o.y + o.h - 1;

        px1 = p.x;              py1 = p.y;
        px2 = p.x + 7;          py2 = p.y + 7;

        bool in_x = false, in_y = false;
        if ((px1 >= ox1 && px1 <= ox2) || (px2 >= ox1 && px2 <= ox2)) in_x = true;
        if ((py1 >= oy1 && py1 <= oy2) || (py2 >= oy1 && py2 <= oy2)) in_y = true;

        if (in_x && in_y) return i;
    }
    return -1;
}