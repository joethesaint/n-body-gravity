#include "body.h"
#include <math.h>
#include <stdlib.h>

void init_simulation(Body bodies[MAX_BODIES]) {
    for (int i = 0; i < MAX_BODIES; i++) {
        bodies[i].active = 0;
    }

    // Add a central "sun"
    bodies[0].active = 1;
    bodies[0].mass = 10000.0;
    bodies[0].pos = (Vec2d){SCREEN_WIDTH / 2.0, SCREEN_HEIGHT / 2.0};
    bodies[0].vel = (Vec2d){0.0, 0.0};
    bodies[0].acc = (Vec2d){0.0, 0.0};
    bodies[0].color = (SDL_Color){255, 255, 0, 255};
    bodies[0].trail_head = 0;

    // Add an orbiting "planet"
    bodies[1].active = 1;
    bodies[1].mass = 100.0;
    bodies[1].pos = (Vec2d){SCREEN_WIDTH / 2.0 + 200, SCREEN_HEIGHT / 2.0};
    bodies[1].vel = (Vec2d){0.0, sqrt(G * bodies[0].mass / 200.0)}; // Circular orbit velocity
    bodies[1].acc = (Vec2d){0.0, 0.0};
    bodies[1].color = (SDL_Color){0, 150, 255, 255};
    bodies[1].trail_head = 0;
}

void add_body(Body bodies[MAX_BODIES], double x, double y) {
    for (int i = 0; i < MAX_BODIES; i++) {
        if (!bodies[i].active) {
            bodies[i].active = 1;
            bodies[i].mass = (rand() % 100) + 50.0;
            bodies[i].pos = (Vec2d){x, y};
            bodies[i].vel = (Vec2d){(rand() % 200) - 100, (rand() % 200) - 100};
            bodies[i].acc = (Vec2d){0.0, 0.0};
            bodies[i].color = (SDL_Color){rand() % 255, rand() % 255, rand() % 255, 255};
            bodies[i].trail_head = 0;
            return;
        }
    }
}

void update_simulation(Body bodies[MAX_BODIES], float dt) {
    // 1. Reset acceleration
    for (int i = 0; i < MAX_BODIES; i++) {
        if (bodies[i].active) {
            bodies[i].acc = (Vec2d){0.0, 0.0};
        }
    }

    // 2. Calculate gravitational forces and update acceleration
    for (int i = 0; i < MAX_BODIES; i++) {
        for (int j = 0; j < MAX_BODIES; j++) {
            if (i == j || !bodies[i].active || !bodies[j].active) continue;

            double dx = bodies[j].pos.x - bodies[i].pos.x;
            double dy = bodies[j].pos.y - bodies[i].pos.y;
            double dist_sq = dx * dx + dy * dy;
            
            // Avoid division by zero and huge forces at close range
            if (dist_sq < 100.0) dist_sq = 100.0;

            double dist = sqrt(dist_sq);
            double force = G * bodies[j].mass / dist_sq;

            bodies[i].acc.x += force * dx / dist;
            bodies[i].acc.y += force * dy / dist;
        }
    }

    // 3. Update velocity and position (Integration)
    for (int i = 0; i < MAX_BODIES; i++) {
        if (bodies[i].active) {
            bodies[i].vel.x += bodies[i].acc.x * dt;
            bodies[i].vel.y += bodies[i].acc.y * dt;
            bodies[i].pos.x += bodies[i].vel.x * dt;
            bodies[i].pos.y += bodies[i].vel.y * dt;

            // Update trail
            bodies[i].trail[bodies[i].trail_head] = bodies[i].pos;
            bodies[i].trail_head = (bodies[i].trail_head + 1) % BODY_TRAIL_LENGTH;
        }
    }
}

void draw_circle(SDL_Renderer *renderer, int x, int y, int radius, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    for (int w = 0; w < radius * 2; w++) {
        for (int h = 0; h < radius * 2; h++) {
            int dx = radius - w;
            int dy = radius - h;
            if ((dx*dx + dy*dy) <= (radius * radius)) {
                SDL_RenderDrawPoint(renderer, x + dx, y + dy);
            }
        }
    }
}

void draw_simulation(SDL_Renderer *renderer, Body bodies[MAX_BODIES]) {
    // Draw trails
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    for (int i = 0; i < MAX_BODIES; i++) {
        if (bodies[i].active) {
            for (int j = 0; j < BODY_TRAIL_LENGTH; j++) {
                int trail_index = (bodies[i].trail_head - j - 1 + BODY_TRAIL_LENGTH) % BODY_TRAIL_LENGTH;
                if (bodies[i].trail[trail_index].x == 0 && bodies[i].trail[trail_index].y == 0) continue; // Skip empty trail points
                
                float alpha = 255 * (1.0f - (float)j / BODY_TRAIL_LENGTH);
                SDL_SetRenderDrawColor(renderer, bodies[i].color.r, bodies[i].color.g, bodies[i].color.b, alpha);
                SDL_RenderDrawPoint(renderer, bodies[i].trail[trail_index].x, bodies[i].trail[trail_index].y);
            }
        }
    }
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

    // Draw bodies
    for (int i = 0; i < MAX_BODIES; i++) {
        if (bodies[i].active) {
            int radius = (int)cbrt(bodies[i].mass) / 2; // Cube root to scale radius visually
            if (radius < 2) radius = 2;
            draw_circle(renderer, bodies[i].pos.x, bodies[i].pos.y, radius, bodies[i].color);
        }
    }
}
