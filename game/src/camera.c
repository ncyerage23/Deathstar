/*
 * Death Star -- Camera source
 */


#include "camera.h"
#include "level.h"
#include "player.h"

Camera cam;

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
