/*
 * DS Supersystem -- main
 * 
 * 
 */


#include "ds_engine.h"
#include "c_control.h"

int main(int argc, char *argv[])
{
    if (!engine_init()) {
        printf("initialization failed :(\n");
        return 1;
    }

    game_init();

    while (control.running) {
        clock_startFrame(&control.clock);
        if (!input_update(&control.input)) break;

        game_update();

        render_start(&control.renderer);
        
        game_draw();

        render_end(&control.renderer);
        clock_endFrame(&control.clock);
    }

    engine_close();
    return 0;
}