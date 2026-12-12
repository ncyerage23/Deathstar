/*
 * Death Star -- enemy header 
 * 
 * Basically copying the objlist thing, but for enemies. 
 * Just one enemy type right now, but I'll add more later. 
 * Idk how, but yeah, this is chill. 
 */

#ifndef ENEMY_H
#define ENEMY_H

#include <stdbool.h>

/* ----- BASIC ENEMY ----- */
typedef enum {
    WALKING,
    E_IDLE,
    SEE_PLAYER,
    CHASE_PLAYER
} EnemyState;

typedef struct enemy {
    bool shown;

    int w, h;
    float x, y;

    int sprite;
    int anim;
    bool right;

    EnemyState state;
} enemy;


/* ----- ENEMY LIST ----- */
#define MAX_ENEMY  10

typedef struct enemy_list {
    enemy arr[MAX_ENEMY];
    int n;
} enemy_list;

extern enemy_list en_list;
void enlist_update();
void enlist_draw();
void enlist_clear();

int spawn_enemy(int x, int y, bool right);      // returns enemy ID
void enlist_setShown(int en_id, bool shown);
enemy* enlist_get(int en_id);
int enlist_checkCollision();



#endif