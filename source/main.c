#include "../header/main.h"

int is_running = FALSE;
Uint64 last_frametime;
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
ParticleSystem particles;

ParticleSystem particles_create(void) {
    ParticleSystem p = {0};

    p.position_x = vector_create(sizeof(float));
    p.position_y = vector_create(sizeof(float));
    p.velocity_x = vector_create(sizeof(float));
    p.velocity_y = vector_create(sizeof(float));
    p.mass       = vector_create(sizeof(float));

    return p;
}

void particles_push(ParticleSystem *p, float position_x, float position_y, float velocity_x, float velocity_y, float mass) {
    vector_push(&p->position_x, &position_x);
    vector_push(&p->position_y, &position_y);
    vector_push(&p->velocity_x, &velocity_x);
    vector_push(&p->velocity_y, &velocity_y);
    vector_push(&p->mass, &mass);
    p->size++;
}

void particles_destroy(ParticleSystem *p)
{
    vector_destroy(&p->position_x, NULL);
    vector_destroy(&p->position_y, NULL);
    vector_destroy(&p->velocity_x, NULL);
    vector_destroy(&p->velocity_y, NULL);
    vector_destroy(&p->mass, NULL);
}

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
    particles = particles_create();

    vector_reserve(&particles.position_x, MAX_ENTITIES);
    vector_reserve(&particles.position_y, MAX_ENTITIES);
    vector_reserve(&particles.velocity_x, MAX_ENTITIES);
    vector_reserve(&particles.velocity_y, MAX_ENTITIES);
    vector_reserve(&particles.mass, MAX_ENTITIES);

    for (int i = 0; i < MAX_ENTITIES; ++i) {
        float pos_x = rand() % WINDOW_WIDTH;
        float pos_y = rand() % WINDOW_HEIGHT;

        float vel_x = 0.0f;
        float vel_y = 0.0f;

        float mass = rand() % (MINIMUM_MASS * 3) + MINIMUM_MASS;

        particles_push(&particles, pos_x, pos_y, vel_x, vel_y, mass);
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
    Uint64 current_time = SDL_GetPerformanceCounter();
    
    float delta_time = (float)(current_time - last_frametime) / (float)SDL_GetPerformanceFrequency();
    last_frametime = current_time;
    //printf("%f\n", 1.0f / delta_time);
    
    float mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);
    
    float *px   = particles.position_x.data;
    float *py   = particles.position_y.data;
    float *vx   = particles.velocity_x.data;
    float *vy   = particles.velocity_y.data;
    float *mass = particles.mass.data;

    for (size_t i = 0; i < particles.size; ++i) {
        float dx = mouseX - px[i];
        float dy = mouseY - py[i];

        float length = sqrtf(dx * dx + dy * dy);

        if (length > 0.0f) {
            dx /= length;
            dy /= length;
        }

        if (DISTANCE_FROM_CENTER_ENABLED) {
            if (length < mass[i] / 4.0f) {
                dx = -dx;
                dy = -dy;
            }
        }

        float force = mass[i] * mass[i] * 0.01f;

        dx *= force;
        dy *= force;

        vx[i] += dx * delta_time;
        vy[i] += dy * delta_time;

        px[i] += vx[i] * delta_time;
        py[i] += vy[i] * delta_time;

        if (FRICTION_ENABLED) {
            float damping = powf(0.95f, delta_time * 60.0f);
            vx[i] *= damping;
            vy[i] *= damping;
        }

        px[i] = SDL_clamp(px[i], 0.0f, (float)WINDOW_WIDTH);
        py[i] = SDL_clamp(py[i], 0.0f, (float)WINDOW_HEIGHT);
    }
}

void drawParticles() {
    for (size_t i = 0; i < particles.size; ++i)
    {
        float *px   = particles.position_x.data;
        float *py   = particles.position_y.data;
        float *mass = particles.mass.data;

        Uint8 R = 0, G = 0, B = 0;

        if (mass[i] <= MINIMUM_MASS * 1.5f) {
            B = 255;
        } else if (mass[i] <= MINIMUM_MASS * 2.0f) {
            G = 255;
        } else {
            R = 255;
        }

        SDL_SetRenderDrawColor(renderer, R, G, B, (Uint8)*mass);

        SDL_FRect rect = {
            px[i] - PARTICLE_SIZE * 0.5f,
            py[i] - PARTICLE_SIZE * 0.5f,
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
    srand((unsigned int)time(NULL));

    is_running = initialize_window();

    if (!is_running) {
        return EXIT_FAILURE;
    }

    setup();

    last_frametime = SDL_GetPerformanceCounter();

    while (is_running) {
        process_input();
        update();
        draw();
    }

    particles_destroy(&particles);
    destroy_window();

    return EXIT_SUCCESS;
}