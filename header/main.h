#ifndef MAIN_H
#define MAIN_H

#include <SDL3/SDL.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

#include "vector.h"

#define TRUE 1
#define FALSE 0

#define WINDOW_WIDTH 1920
#define WINDOW_HEIGHT 1080
#define FPS 144
#define FRAMETIME (1000 / FPS)
#define MAX_ENTITIES 250000
#define PARTICLE_SIZE 2

#define MINIMUM_MASS 800
#define FRICTION_ENABLED 0
#define DISTANCE_FROM_CENTER_ENABLED 0

// friction = 0
// 200, 500, 800

extern int is_running;
extern Uint64 last_frametime;
extern SDL_Window *window;
extern SDL_Renderer *renderer;

typedef struct ParticleSystem {
    vector position_x;
    vector position_y;
    vector velocity_x;
    vector velocity_y;
    vector mass;
    size_t size;
} ParticleSystem;

extern ParticleSystem particles;

#endif