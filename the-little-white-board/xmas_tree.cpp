#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <math.h>

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

void DrawFilledCircle(SDL_Renderer *renderer, float cx, float cy, float radius, SDL_FColor color) {
    SDL_SetRenderDrawColorFloat(renderer, color.r, color.g, color.b, color.a);

    for (float dy = -radius; dy <= radius; dy += 1.0f) {
        float dx = sqrtf(radius * radius - dy * dy);
        SDL_RenderLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("Example Renderer Lines", "1.0", "com.example.renderer-lines");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("examples/renderer/lines", 640, 480, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderLogicalPresentation(renderer, 640, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    int i;
    // static const SDL_FPoint line_points[] = {
    //     { 100, 354 }, { 220, 230 }, { 140, 230 }, { 320, 100 }, { 500, 230 },
    //     { 420, 230 }, { 540, 354 }, { 400, 354 }, { 100, 354 }
    // };

    // SDL_SetRenderDrawColor(renderer, 100, 100, 100, SDL_ALPHA_OPAQUE);
    // SDL_RenderClear(renderer);

    SDL_FColor green = { 34.0f / 255.0f, 139.0f / 255.0f, 34.0f / 255.0f, 0.75f };

    SDL_Vertex tree_vertices[] = {
        // --- Top Triangle ---
        { { 320.0f, 100.0f }, green, { 0.0f, 0.0f } }, // Top peak
        { { 140.0f, 230.0f }, green, { 0.0f, 0.0f } }, // Left corner
        { { 500.0f, 230.0f }, green, { 0.0f, 0.0f } }, // Right corner

        // --- Bottom Trapezoid (Triangle 1 of 2) ---
        { { 220.0f, 230.0f }, green, { 0.0f, 0.0f } }, // Top-left
        { { 100.0f, 354.0f }, green, { 0.0f, 0.0f } }, // Bottom-left
        { { 540.0f, 354.0f }, green, { 0.0f, 0.0f } }, // Bottom-right

        // --- Bottom Trapezoid (Triangle 2 of 2) ---
        { { 220.0f, 230.0f }, green, { 0.0f, 0.0f } }, // Top-left
        { { 420.0f, 230.0f }, green, { 0.0f, 0.0f } }, // Top-right
        { { 540.0f, 354.0f }, green, { 0.0f, 0.0f } }  // Bottom-right
    };

    SDL_SetRenderDrawColor(renderer, 15, 25, 50, 0.3);
    // SDL_SetRenderDrawColor(renderer, 135, 206, 235, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);

    // moon
    SDL_FColor moon_color = { 255.0f / 255.0f, 245.0f / 255.0f, 180.0f / 255.0, 0.65f};
    DrawFilledCircle(renderer, 550.0f, 70.0f, 35.0f, moon_color);

    SDL_RenderGeometry(renderer, NULL, tree_vertices, 9, NULL, 0);

    SDL_SetRenderDrawColor(renderer, 127, 49, 32, 0.2);
    // SDL_RenderLine(renderer, 240, 450, 400, 450);
    // SDL_RenderLine(renderer, 240, 356, 400, 356);
    // SDL_RenderLine(renderer, 240, 356, 240, 450);
    // SDL_RenderLine(renderer, 400, 356, 400, 450);
    SDL_FRect rect = { 240.0f, 356.0f, 160.0f, 94.0f };
    SDL_RenderFillRect(renderer, &rect);

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 0.3);
    // SDL_RenderLines(renderer, line_points, SDL_arraysize(line_points));

    for (i=0; i<360; i++){
        const float size = 30.0f;
        const float x = 320.0f;
        const float y = 95.0f - (size / 2.0f);
        const float r = (float) i * (SDL_PI_F / 180.0f);
        SDL_SetRenderDrawColor(renderer, 40, SDL_rand(256), SDL_rand(256), 0.4);
        SDL_RenderLine(renderer, x, y, x + SDL_cos(r) * size, y + SDL_sin(r) * size);
    }
    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = NULL;
    }

    if (window) {
        SDL_DestroyWindow(window);
        window = NULL;
    }
}