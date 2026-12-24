/*
 * Death Star -- main? idk
 * 
*/

#include "ds_engine.h"
#include "deathstar.h"
#include "object.h"
#include "enemy.h"


bool has_key, has_coin;
bool debug = false;
GameMode current_gm;
Camera cam;


void game_init()
{
    player_init();

    has_key = false;
    has_coin = false;

    level_init();
    
    current_gm = START;

    cam.x = 0;
    cam.y = 0;
}


static int clamp_cam(int target, int room_px)
{
    int max = room_px - 128;
    if (target > max) target = max;
    if (target < 0)   target = 0;
    return target;
}

void cam_update()
{

    level* l = &lvl_ctrl.arr[lvl_ctrl.current_level];

    cam.x = clamp_cam((int)p.x - 32, l->w * 8);  // same framing you have now
    cam.y = clamp_cam((int)p.y - 60, l->h * 8);  // vertically centered
}


void game_update()
{
    if (current_gm == PLAY) {
        player_update();
        enlist_update();

        cam_update();

        int en_collide = enlist_checkCollision();
        if (en_collide != -1) {
            reset_level();
            return;
        }

        level_update();

        if (buttonp(DS_ESCAPE)) current_gm = PAUSE;
    }

    else if (current_gm == PAUSE) {
        if (buttonp(DS_X) && !to_intro) current_gm = PLAY;
        else if (buttonp(DS_X) && to_intro) { current_gm = INTRO; to_intro = false; }
        else if (buttonp(DS_ESCAPE)) current_gm = START;
    }

    else if (current_gm == START) {
        if (buttonp(DS_X) || buttonp(DS_C)) {
            current_gm = INTRO;
            start_intro();
        }

        else if (buttonp(DS_ESCAPE)) quit();
    }

    else if (current_gm == WIN || current_gm == LOSE) {
        if (buttonp(DS_ESCAPE)) quit();
        else if (buttonp(DS_X) || buttonp(DS_C)) current_gm = START;
    }

    else if (current_gm == INTRO) {
        if (buttonp(DS_ESCAPE)) { current_gm = PAUSE; to_intro = true; }

        if (buttonp(DS_C)) {
            current_gm = PLAY;
            load_level(0);
        }

        intro_update();
    }
    
}



void game_draw()
{   
    if (current_gm == PLAY) {
        layer(LAYER_BACKGROUND);
        splash(0, 0, 0);

        layer(LAYER_LEVEL);

        if (lvl_ctrl.arr[lvl_ctrl.current_level].w >= 16 || lvl_ctrl.arr[lvl_ctrl.current_level].h >= 16) 
            map2(cam.x, cam.y);
        else 
            map();
        

        layer(LAYER_SPRITE);
        objlist_draw();
        enlist_draw();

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
        if (lvl_ctrl.arr[lvl_ctrl.current_level].w >= 16 || lvl_ctrl.arr[lvl_ctrl.current_level].h >= 16) 
            map2(cam.x, cam.y);
        else 
            map();

        layer(LAYER_SPRITE);
        enlist_draw();
        objlist_draw();

        player_draw();

        layer(LAYER_FOREGROUND);
        splash(4, 32, 48);
    }

    else if (current_gm == INTRO) {
        intro_draw();
    }
}