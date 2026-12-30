/*
 * Death Star -- player code 
 */

#include "deathstar.h"
#include "player.h"
#include "camera.h"
#include "level.h"

player p;

float jump_velocity = -5.0;


void player_init()
{
    p.x = 0;
    p.y = 0;

    p.dx = 0;
    p.dy = 0;

    p.w = 8;
    p.h = 8;

    p.sprite = 0;
    p.state = IDLE;
    p.right = true;

    p.anim = 0;
}


const char* get_pstate()
{
    switch (p.state) {
        case IDLE: 
            return "IDLE";
        case RUNNING:
            return "RUNNING";
        case JUMPING:
            return "JUMPING";
        case FALLING:
            return "FALLING";
        default:
            return "LANDED";
    }
}


int collide_up(int x, int y) {
    int left = mapget(x, y);
    int right = mapget(x+7, y);
    return (left == 0 && right == 0) ? 0 : (left == 0) ? right : left;
}

int collide_down(int x, int y) {
    int left = mapget(x, y+7);
    int right = mapget(x+7, y+7);
    return (left == 0 && right == 0) ? 0 : (left == 0) ? right : left;
}

int collide_left(int x, int y) {
    int up = mapget(x, y);
    int down = mapget(x, y+7);
    return (up == 0 && down == 0) ? 0 : (up == 0) ? down : up;
}

int collide_right(int x, int y) {
    int up = mapget(x+7, y);
    int down = mapget(x+7, y+7);
    return (up == 0 && down == 0) ? 0 : (up == 0) ? down : up;
}


void player_update()
{
    /* ----- X AXIS ----- */
    if (button(DS_RIGHT))   { 
        p.right = true; 
        p.dx = 1; 
    }

    else if (button(DS_LEFT))    { 
        p.right = false; 
        p.dx = -1; 
    }

    else 
        p.dx = 0;
    

    /* ----- Y AXIS ----- */
    if (buttonp(DS_X) && p.state != JUMPING && p.state != FALLING) {
        p.dy += jump_velocity;
        p.state = JUMPING;
    }

    if (p.dy > 0)
        p.state = FALLING;
    
    p.dy += GRAVITY;
    

    /* ----- CHECKING COLLISION ----- */
    if (collide_down(p.x + p.dx, p.y + p.dy) > 0) {
        p.dy = 0;
    }

    if (collide_left(p.x + p.dx, p.y + p.dy) > 0 || collide_right(p.x + p.dx, p.y + p.dy) > 0)
        p.dx = 0;
    
    if (p.state == JUMPING && collide_up(p.x + p.dx, p.y + p.dy) > 0) {
        p.dy = 0;
        p.state = FALLING;
    }

    if (collide_down(p.x + p.dx, p.y + p.dy) == 11 || p.y > lvl_ctrl.arr[lvl_ctrl.current_level].h * 8)
        reset_level();

    p.x += p.dx;
    p.y += p.dy;

    if (p.dy == 0.0f && p.dx != 0.0f)
        p.state = RUNNING;

    if (p.dx == 0.0f && p.dy == 0.0f)
        p.state = IDLE;


    /* ----- ANIMATE ----- */
    switch (p.state)
    {
        case JUMPING:
            p.sprite = 3;
            break;
        
        case FALLING:
            p.sprite = 0;
            break;
        
        case RUNNING:
            int t = time();
            if (t - p.anim > 8) {
                p.anim = t;
                p.sprite++;
                
                if (p.sprite > 2) p.sprite = 1;
            }
            break;
        
        default:
            p.sprite = 0;
            break;
    }
}


void player_draw()
{
    sprite(p.sprite, (int)p.x - cam.x, (int)p.y - cam.y, !p.right, false);
}
