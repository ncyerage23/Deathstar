/*
 * Death Star -- player header
 * 
 * Just player stuff. Forgot about this one, lol
 * 
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>

typedef enum {
    IDLE,
    RUNNING,
    JUMPING,
    FALLING,
    LANDED,
} PlayerState;

typedef struct player {
    float x, y;
    float dx, dy;

    int w, h;
    int sprite;

    PlayerState state;
    bool right;

    int anim;
} player;

extern player p;
void player_init();
void player_update();
void player_draw();

#endif