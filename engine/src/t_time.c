/*
 * Time -- for frame rate cap. Very simple, but I'll need to watch the tutorial. 
 * 
 * Yeah
 */

#include "t_time.h"

bool clock_init(dclock* c, int fps)
{
    c->frame = 0;
    c->target_fps = fps;

    // float target = (1000.0f / fps);
    // c->target_frame_time = target;

    c->target_frame_time = 
        (double)SDL_GetPerformanceFrequency() / fps;

    c->start_frame = 0;
    c->end_frame = 0;

    return true;
}

void clock_close(dclock* c)
{

}


int clock_getFrame(dclock* c)
{
    if (c) return c->frame;
    return -1;
}

void clock_startFrame(dclock* c)
{
    if (!c) return;
    c->start_frame = SDL_GetPerformanceCounter();
}

void clock_endFrame(dclock* c)
{
    if (!c) return;

    c->end_frame = SDL_GetPerformanceCounter();
    uint64_t elapsed = c->end_frame - c->start_frame;

    if (elapsed < c->target_frame_time) {
        double remaining = c->target_frame_time - elapsed;
        uint32_t delay = (uint32_t)(remaining * 1000.0 / SDL_GetPerformanceFrequency());

        if (delay > 0) SDL_Delay(delay);
    }

    c->frame++;
}