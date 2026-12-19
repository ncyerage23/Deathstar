/*
 * Data (?) -- game asset loading. Probably get a better name
 * 
 * I now have two sprite sheets, so I'm gonna use this to load them,
 * and also to access them (rects) and stuff. 
 * 
 */

#include "d_data.h"


/* ----- HELPER DECLARATIONS ----- */
SDL_Texture* loadTexture(const char* path, SDL_Renderer* renderer);
void set_rects(ddata* data);


/* ----- INIT/CLOSE ----- */
bool data_init(ddata* data, const char* actor_path, const char* tile_path, SDL_Renderer* renderer)
{
    if ( !(SDL_WasInit(SDL_INIT_VIDEO) & SDL_INIT_VIDEO) ) {
        printf("SDL was not initialized.\n");
        return false;
    }

    if (IMG_Init(0) == 0) {
        printf("SDL Image was not initialized.\n");
        return false;
    }


    // load sprite sheets
    data->actors = loadTexture(actor_path, renderer);
    data->tiles = loadTexture(tile_path, renderer);

    // set sprite/tile rects
    set_rects(data);

    return true;
}


void data_close(ddata* data)
{
    SDL_DestroyTexture(data->actors);
    data->actors = NULL;

    SDL_DestroyTexture(data->tiles);
    data->tiles = NULL;

    for (int i = 0; i < data->room_count; i++)
        free(data->room_list[i].layout);
    data->room_count = 0;
    
    for (int i = 0; i < data->splash_count; i++) {
        SDL_DestroyTexture(data->splash_list[i]);
        data->splash_list[i] = NULL;
    }
}


/* ----- HELPERS ----- */
SDL_Texture* loadTexture(const char* path, SDL_Renderer* renderer)
{
    SDL_Texture* newtex = NULL;

    SDL_Surface* loadedSurface = IMG_Load(path);
    if (loadedSurface == NULL) {
        printf( "Unable to load image %s. SDL_image Error: %s\n", path, IMG_GetError() );
    }

    else {
        // SDL_SetColorKey(loadedSurface, SDL_TRUE, SDL_MapRGB(loadedSurface->format, 0, 0xff, 0xff));

        newtex = SDL_CreateTextureFromSurface(renderer, loadedSurface);
        if (newtex == NULL) {
            printf( "Unable to create texture from %s SDL Error: %s\n", path, SDL_GetError());
        }
    
        SDL_FreeSurface(loadedSurface);
    }

    return newtex;
}


void set_rects(ddata* data)
{
    // actor rects
    for (int i = 0; i < ACTOR_SPRITE_COUNT; i++) {
        int x, y;
        
        x = TILE_LEN * (i % SHEET_ROW);
        y = TILE_LEN * (i / SHEET_ROW);
        
        data->actor_rects[i] = (SDL_Rect){ x, y, TILE_LEN, TILE_LEN };
    }

    // tile rects
    for (int i = 0; i < TILE_COUNT; i++) {
        int x, y;

        x = TILE_LEN * (i % SHEET_ROW);
        y = TILE_LEN * (i / SHEET_ROW);

        data->tile_rects[i] = (SDL_Rect){ x, y, TILE_LEN, TILE_LEN };
    }
}



bool data_map_load(ddata* data, const char* path)
{
    FILE* m = fopen(path, "r");
    if (m == NULL) return false;

    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {
            fscanf(m, "%d", &data->map[y * 16 + x]);
        }
    }

    fclose(m);
    return true;
}



int data_load_room(ddata* data, const char* path)
{
    if (!data || data->room_count >= MAX_ROOMS-1) return -1;

    FILE* f = fopen(path, "r");
    if (f == NULL) return false;

    int n = data->room_count;
    droom* room = &data->room_list[n];

    fscanf(f, "%d %d", &room->w, &room->h);
    room->layout = (int*)malloc(sizeof(int) * room->w * room->h);

    for (int y = 0; y < room->h; y++) {
        for (int x = 0; x < room->w; x++) {
            fscanf(f, "%d", &room->layout[y * room->w + x]);
        }
    }

    data->room_count++;
    return n;
}


int data_load_splash(ddata* data, SDL_Renderer* renderer, const char* path)
{
    if (!data || data->splash_count >= SPLASH_MAX-1) return -1;
    data->splash_list[data->splash_count] = loadTexture(path, renderer);
    data->splash_count++;
    return data->splash_count-1;
}