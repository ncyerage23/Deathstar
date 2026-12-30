/* DEATHSTAR -- intro skit thing */

#include "deathstar.h"
#include "level.h"

bool to_intro = false;
float ipx, ipy;
float iex, iey;
int ianim;

typedef enum {
    INTRO_APPROACH,
    INTRO_WAIT1,
    INTRO_ENEMY_APPROACH,
    INTRO_WHAT,
    INTRO_PRINCESS,
    INTRO_NO,
    INTRO_BRIDGE_GONE,
    INTRO_PLAYER_DROP,
    INTRO_END
} IntroState;
IntroState istate;

void start_intro()
{
    to_intro = false;
    ipx = -8; ipy = 104;
    iex = 128; iey = 56;
    istate = INTRO_APPROACH;
    ianim = 0;
    load_level(6);
}

void intro_update()
{
    switch (istate) 
    {
        case INTRO_APPROACH:
            if (ipx <= 56) ipx += 0.45;
            else istate = INTRO_ENEMY_APPROACH;
            break;
        
        case INTRO_WAIT1:
            if (ianim <= 40) ianim++;
            else { istate = INTRO_ENEMY_APPROACH; ianim = 0; }
            break;
        
        case INTRO_ENEMY_APPROACH:
            if (iex >= 116) iex -= 0.45;
            else istate = INTRO_WHAT;
            break;

        case INTRO_WHAT:
            if (ianim <= 75) ianim++;
            else { istate = INTRO_PRINCESS; ianim = 0; }
            break;

        case INTRO_PRINCESS:
            if (ianim <= 75) ianim++;
            else { istate = INTRO_NO; ianim = 0; }
            break;
        
        case INTRO_NO:
            if (ianim <= 50) ianim++;
            else { istate = INTRO_BRIDGE_GONE; ianim = 0; }
            break;

        case INTRO_BRIDGE_GONE:
            if (ianim <= 45) ianim++;
            else { istate = INTRO_PLAYER_DROP; ianim = 0; }
            break;
        
        case INTRO_PLAYER_DROP:
            if (ipy <= 136) ipy += 0.75;
            else istate = INTRO_END;
            if (ianim % 8 == 0) iey = 55;
            else iey = 56;
            ianim++;
            break;
        
        case INTRO_END:
            current_gm = PLAY;
            load_level(0);
            break;

        default:
            break;
    }
}

void intro_draw()
{
    splash(0, 0, 0);

    map();

    if (istate == INTRO_WHAT) {
        int qx = iex+4;
        int qy = iey-4;
        uint32_t c = 0xffffffff;
        pixel(qx, qy, c);
        pixel(qx, qy-2, c);
        pixel(qx, qy-3, c);
        pixel(qx+1, qy-4, c);
        pixel(qx+2, qy-5, c);
        pixel(qx+2, qy-6, c);
        pixel(qx+2, qy-7, c);
        pixel(qx+1, qy-8, c);
        pixel(qx, qy-8, c);
        pixel(qx-1, qy-7, c);
    }

    else if (istate == INTRO_PRINCESS) {
        sprite(8, ipx, ipy - 16, false, false);
    }

    else if (istate == INTRO_NO) {
        line(115, 44, 120, 49, 0xffffffff);
        line(115, 49, 120, 44, 0xffffffff);
    }

    else if (istate == INTRO_BRIDGE_GONE || istate == INTRO_PLAYER_DROP) {
        DS_Rect test = { 40, 112, 48, 8 };
        rectF(&test, 0x000000ff);
    }

    sprite(0, (int)ipx, (int)ipy, false, false);
    sprite(4, (int)iex, (int)iey, true, false);
    tile(5, 112, 104);

    
}