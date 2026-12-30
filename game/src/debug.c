/*
 * Death Star -- debug test thingy
 * 
*/


#include "deathstar.h"
#include "enemy.h"
#include "object.h"
#include "player.h"
#include "camera.h"
#include "level.h"


/* ----- CONFIGS (what's drawn) ----- */
bool player_box = false;
bool enemy_box = false;
bool obj_box = false;

bool level_num = false;
bool player_pos = true;
bool player_norm_pos = true;
bool cam_pos = true;
bool cam_norm = true;
bool player_d = false;


/* ----- HELPER DECLARATIONS ----- */
int text_y = 0;
void print_line(char* line);
void debug_boxes();
void print_debug_text();


/* ----- MAIN DEBUG FUNCTION ----- */
void debug_view()
{
    // collision boxes
    debug_boxes();

    // debug text
    print_debug_text();
}



/* ----- HELPERS ----- */
void debug_boxes()
{
    if (obj_box) {
        for (int i = 0; i < obj_list.n; i++) {
            object* o = &obj_list.arr[i];
            if (!o->shown) continue;
            DS_Rect or = { (int)p.x - o->x, (int)p.x - o->y, o->w, o->h };
            rect(&or, 0x00ff00ff);
        }
    }

    if (enemy_box) {
        for (int i = 0; i < en_list.n; i++) {
            enemy* e = &en_list.arr[i];
            if (!e->shown) continue;
            DS_Rect er = { (int)p.x - (int)e->x, (int)p.x - (int)e->y, e->w, e->h };
            rect(&er, 0xff0000ff);
        }
    }

    if (player_box) {
        DS_Rect pr = { (int)p.x - cam.x, (int)p.y - cam.y, p.w, p.h };
        rect(&pr, 0x0000ffff);
    }
}


void print_line(char* line) {
    text(line, 0, text_y, 0xffffffff, true);
    text_y += 17;
}


void print_debug_text()
{
    char line[64];
    text_y = 0;

    if (level_num) {
        snprintf(line, sizeof(line), "LEVEL: %d", lvl_ctrl.current_level);
        print_line(line);
    }

    if (player_pos) {
        snprintf(line, sizeof(line), "PLAYER: (%d, %d)", (int)p.x, (int)p.y);
        print_line(line);
    }

    if (player_norm_pos) {
        snprintf(line, sizeof(line), "PLAYER (norm): (%d, %d)", (int)(p.x / 8), (int)(p.y / 8));
        print_line(line);
    }

    if (player_d) {
        snprintf(line, sizeof(line), "PLAYER D: (%.2f, %.2f)", p.dx, p.dy);
        print_line(line);
    }

    if (cam_pos) {
        snprintf(line, sizeof(line), "CAMERA: (%d, %d)", cam.x, cam.y);
        print_line(line);
    }

    if (cam_norm) {
        snprintf(line, sizeof(line), "CAMERA (norm): (%d, %d)", cam.x/8, cam.y/8);
        print_line(line);
    }
}
