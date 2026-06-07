#ifndef BODY_H
#define BODY_H

#include <SDL2/SDL.h>

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define MAX_BODIES 100
#define G 100.0f // Gravitational constant
#define BODY_TRAIL_LENGTH 200

typedef struct {
    double x, y;
} Vec2d;

typedef struct {
    Vec2d pos;
    Vec2d vel;
    Vec2d acc;
    double mass;
    int active;
    SDL_Color color;
    Vec2d trail[BODY_TRAIL_LENGTH];
    int trail_head;
} Body;

void init_simulation(Body bodies[MAX_BODIES]);
void add_body(Body bodies[MAX_BODIES], double x, double y);
void update_simulation(Body bodies[MAX_BODIES], float dt);
void draw_simulation(SDL_Renderer *renderer, Body bodies[MAX_BODIES]);

#endif // BODY_H
