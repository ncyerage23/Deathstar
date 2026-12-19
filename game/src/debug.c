/*
 * Death Star -- debug test thingy
 * 
*/


#include "deathstar.h"
#include "enemy.h"
#include "object.h"

void debug_view()
{
    for (int i = 0; i < obj_list.n; i++) {
        object* o = &obj_list.arr[i];
        if (!o->shown) continue;
        DS_Rect or = { o->x, o->y, o->w, o->h };
        rect(&or, 0x00ff00ff);
    }

    for (int i = 0; i < en_list.n; i++) {
        enemy* e = &en_list.arr[i];
        if (!e->shown) continue;
        DS_Rect er = { (int)e->x, (int)e->y, e->w, e->h };
        rect(&er, 0xff0000ff);
    }
    
    DS_Rect pr = { (int)p.x, (int)p.y, p.w, p.h };
    rect(&pr, 0x0000ffff);


    char line[64];
    snprintf(line, sizeof(line), "X: %d", (int)p.x);
    text(line, 0, 0, 0xffffffff);

    snprintf(line, sizeof(line), "Y: %d", (int)p.y);
    text(line, 0, 17, 0xffffffff);

    snprintf(line, sizeof(line), "LEVEL: %d", lvl_ctrl.current_level);
    text(line, 0, 34, 0xffffffff);
}