/*
 * Death Star -- enemy/enemy_list code 
 */

#include "deathstar.h"
#include "enemy.h"
#include "player.h"
#include "camera.h"

enemy_list en_list;


/* ----- ENEMY STUFF ----- */
float enemy_walking_speed = 0.5;
float enemy_running_speed = 4.0;
int enemy_idle_time = 10;
int enemy_seen_wait_time = 2;
int enemy_walk_anim = 8;
int enemy_hop = 2;


void enemy_patrol(enemy* e)
{
    int t = time();
    int dir = (e->right) ? 1 : -1;

    if (e->state == WALKING) {

        int xcheck = (e->right) ? (e->x + 8) : e->x;

        if (mapget(xcheck, e->y + 8) <= 0) {
            e->state = E_IDLE;
            e->anim = time();
            e->right = !e->right;
        }

        else {
            e->x += enemy_walking_speed * dir;
        }
    }
    
    else if (e->state == E_IDLE) {
        if (t - e->anim > enemy_idle_time) {
            e->state = WALKING;
            e->anim = t;
        }
        
    }

    if (e->state == CHASE_PLAYER) {
        int xcheck = (e->right) ? (e->x + 8) : e->x;
        if (mapget(xcheck, e->y + 8) == 0) {
            e->state = E_IDLE;
            e->anim = time();
            e->right = !e->right;
        }

        else {
            e->x += enemy_running_speed * dir;
        }
    }


    int px = p.x/8;
    int py = p.y/8;
    int ex = e->x/8;
    int ey = e->y/8;

    if (px == ex && py == ey) {
        quit();
    }

    else if ( e->state != SEE_PLAYER && e->state != CHASE_PLAYER && ((e->right && px > ex) || (!e->right && px < ex)) && py == ey ) {
        e->state = SEE_PLAYER;
        e->y -= enemy_hop;
        e->anim = time();
    }

}

void enemy_animate(enemy* e)
{
    int t = time();
    if (e->state == WALKING) {
        if (t - e->anim > enemy_walk_anim) {
            e->anim = t;
            e->sprite++;
            if (e->sprite > 2) e->sprite = 1;
        }
    }

    else if (e->state == E_IDLE) {
        e->sprite = 0;
    }

    else if (e->state == SEE_PLAYER) {
        e->sprite = 0;

        if (t - e->anim > enemy_seen_wait_time) {
            e->y += enemy_hop;
            e->anim = t;
            e->state = CHASE_PLAYER;
        }
    }
}


void enemy_draw(enemy* e)
{
    if (!e->shown) return;
    int ex = (int)e->x - cam.x;
    int ey = (int)e->y - cam.y;
    if (ex < 0 || ey < 0 || ex >= SCREEN_WIDTH || ey >= SCREEN_HEIGHT) return;
    sprite(4+e->sprite, ex, ey, !e->right, false);
}


/* ----- ENEMY_LIST STUFF ----- */
void enlist_update()
{
    for (int i = 0; i < en_list.n; i++) {
        enemy* e = &en_list.arr[i];
        if (!e->shown) continue;
        enemy_patrol(e);
        enemy_animate(e);
    }
}


void enlist_draw()
{
    for (int i = 0; i < en_list.n; i++) 
        enemy_draw(&en_list.arr[i]);
    
}


void enlist_clear()
{
    en_list.n = 0;
}


int spawn_enemy(int x, int y, bool right)
{
    if (en_list.n >= MAX_ENEMY-1) return -1;
    if (mapget(x, y+8) == 0) return -1;

    int out_n = en_list.n;
    en_list.n++;

    en_list.arr[out_n] = (enemy){
        .sprite = 0,
        .right = right,
        .anim = 0,
        .x = x,
        .y = y,
        .w = 8,
        .h = 8,
        .state = E_IDLE,
        .shown = true
    };

    return out_n;
}


void enlist_setShown(int en_id, bool shown)
{
    if (en_id < en_list.n) en_list.arr[en_id].shown = shown;
}


enemy* enlist_get(int en_id)
{
    if (en_id < en_list.n) return &en_list.arr[en_id];
    return NULL;
}


int enlist_checkCollision()
{
    for (int i = 0; i < en_list.n; i++) {
        enemy e = en_list.arr[i];
        if (!e.shown) continue;
        
        int ox1, oy1, ox2, oy2;
        int px1, py1, px2, py2;

        ox1 = e.x;              oy1 = e.y;
        ox2 = e.x + e.w - 1;    oy2 = e.y + e.h - 1;

        px1 = p.x;              py1 = p.y;
        px2 = p.x + 7;          py2 = p.y + 7;

        bool in_x = false, in_y = false;
        if ((px1 >= ox1 && px1 <= ox2) || (px2 >= ox1 && px2 <= ox2)) in_x = true;
        if ((py1 >= oy1 && py1 <= oy2) || (py2 >= oy1 && py2 <= oy2)) in_y = true;

        if (in_x && in_y) return i;
    }
    return -1;
}


