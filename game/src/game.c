/*
 * Death Star -- main? idk
 * 
*/

#include "ds_engine.h"
#include "deathstar.h"
#include "object.h"
#include "enemy.h"
#include "camera.h"
#include "level.h"
#include "player.h"


bool has_key, has_coin;
bool debug = true;
GameMode current_gm;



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

        intro_update();

        if (buttonp(DS_C)) {
            current_gm = PLAY;
            load_level(0);
        }
    }
    
}



void game_draw()
{   
    if (current_gm == PLAY) {
        layer(LAYER_BACKGROUND);

        if (lvl_ctrl.arr[lvl_ctrl.current_level].w >= 16 || lvl_ctrl.arr[lvl_ctrl.current_level].h >= 16) 
            splash_wrap(0, cam.x, cam.y);
        else
            splash_wrap(0, 0, 0);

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