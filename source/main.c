#include "../header/main.h"

int is_running = FALSE;
Uint64 last_frametime;
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
vector particles;

int initialize_window(void) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "%s\n", SDL_GetError());
        return FALSE;
    }

    window = SDL_CreateWindow("Particle simulation", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_BORDERLESS);
    if (!window) {
         fprintf(stderr, "%s\n", SDL_GetError());
         return FALSE;
    }
    SDL_MaximizeWindow(window);

    renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {
        fprintf(stderr, "%s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        return FALSE;
    }
    SDL_SetRenderVSync(renderer, 1);

    return TRUE;
}

void setup(void) {
    particles = vector_create(sizeof(particle));

    for (int i = 0; i <= MAX_ENTITIES; ++i) {
        particle p;

        p.position.x = rand() % WINDOW_WIDTH;
        p.position.y = rand() % WINDOW_HEIGHT;
        p.velocity.x = 0;
        p.velocity.y = 0;
        p.mass = rand() % (MINIMUM_MASS * 3) + MINIMUM_MASS;

        vector_push(&particles, &p);
    }
}

void process_input(void) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch(event.type) {
        case SDL_EVENT_QUIT: 
            is_running = FALSE;
            break;
        case SDL_EVENT_KEY_DOWN:
            if (event.key.key == SDLK_ESCAPE) {
                is_running = FALSE;
            }
            break;
        }
    }
}

void update(void) {
    Uint32 wait_time = FRAMETIME - (SDL_GetTicks() - last_frametime);

    if (wait_time > 0 && wait_time <= FRAMETIME) {
        SDL_Delay(wait_time);
    }

    float delta_time = (SDL_GetTicks() - last_frametime) / 1000.0f;
    //printf("%f\n", 1.0f / delta_time);
    last_frametime = SDL_GetTicks();
    
    float mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);
    for (int i = 0; i < particles.size; i++)
    {
        particle *p = (particle *)vector_at(&particles, i);
        
        vec2 force = {
            mouseX - p->position.x,
            mouseY - p->position.y
        };

        float length = sqrtf(force.x * force.x + force.y * force.y);

        if (length > 0.0f)
        {
            force.x /= length;
            force.y /= length;
        }

        if (DISTANCE_FROM_CENTER_ENABLED) {
            if (length < p->mass / 4.0f) {
                force.x = -force.x;
                force.y = -force.y;
            }
        }
        
        force.x *= p->mass * p->mass * 0.01f;
        force.y *= p->mass * p->mass * 0.01f;

        p->velocity.x += force.x * delta_time;
        p->velocity.y += force.y * delta_time;

        p->position.x += p->velocity.x * delta_time;
        p->position.y += p->velocity.y * delta_time;

        if (FRICTION_ENABLED) {
            p->velocity.x *= 0.95f;
            p->velocity.y *= 0.95f;
        }

        p->position.x = SDL_clamp(p->position.x, 0.0f, WINDOW_WIDTH);
        p->position.y = SDL_clamp(p->position.y, 0.0f, WINDOW_HEIGHT);
    }
}

void drawParticles() {
    for (int i = 0; i < particles.size; i++)
    {
        particle *p = (particle *)vector_at(&particles, i);

        Uint8 R = 0, G = 0, B = 0;
        if (p->mass <= MINIMUM_MASS + MINIMUM_MASS / 2) {
            B = 255 % (int)p->mass;
        } else if (p->mass <= MINIMUM_MASS * 2) {
            G = 255 % (int)p->mass;
        } else {
            R = 255 % (int)p->mass;
        }
        
        SDL_SetRenderDrawColor(renderer, R, G, B, (Uint8)p->mass);

        SDL_FRect rect = {
            p->position.x - PARTICLE_SIZE * 0.5f,
            p->position.y - PARTICLE_SIZE * 0.5f,
            PARTICLE_SIZE,
            PARTICLE_SIZE
        };

        SDL_RenderFillRect(renderer, &rect);
    }
}

void draw(void) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    drawParticles();

    SDL_RenderPresent(renderer);
}

void destroy_window() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(void) {
    is_running = initialize_window();
    srand((unsigned int)time(NULL));

    setup();
    while (is_running) {
        process_input();
        update();
        draw();
    }

    destroy_window();
    return 0;
}