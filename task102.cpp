#include <SDL2/SDL.h>
#include <cmath>
#include <cstdio>

const int SCREEN_WIDTH = 1080;
const int SCREEN_HEIGHT = 520;
const int INITIAL_RADIUS = 30;
const int RADIUS_STEP = 1;

bool gameIsRunning = false;
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
int circleRadius = INITIAL_RADIUS;

bool initializeWindow()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::printf("Error: SDL failed to initialize\nSDL Error: '%s'\n", SDL_GetError());
        return false;
    }

    window = SDL_CreateWindow(
        "Task 102 - Growing Circle",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        0);

    if (!window)
    {
        std::printf("Error: Failed to open window\nSDL Error: '%s'\n", SDL_GetError());
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        std::printf("Error: Failed to create renderer\nSDL Error: '%s'\n", SDL_GetError());
        return false;
    }

    return true;
}

void processInput()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
        {
            gameIsRunning = false;
        }
    }
}

void drawCircle(int centerX, int centerY, int radius)
{
    for (int y = -radius; y <= radius; ++y)
    {
        int xLimit = static_cast<int>(std::sqrt(radius * radius - y * y));
        for (int x = -xLimit; x <= xLimit; ++x)
        {
            SDL_RenderDrawPoint(renderer, centerX + x, centerY + y);
        }
    }
}

void update()
{
    const int centerX = SCREEN_WIDTH / 2;
    const int centerY = SCREEN_HEIGHT / 2;

    circleRadius += RADIUS_STEP;

    bool hitHorizontalEdge = (centerX + circleRadius >= SCREEN_WIDTH) || (centerX - circleRadius <= 0);
    bool hitVerticalEdge = (centerY + circleRadius >= SCREEN_HEIGHT) || (centerY - circleRadius <= 0);

    if (hitHorizontalEdge || hitVerticalEdge)
    {
        circleRadius = INITIAL_RADIUS;
    }
}

void draw()
{
    SDL_SetRenderDrawColor(renderer, 18, 24, 38, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    drawCircle(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, circleRadius);

    SDL_RenderPresent(renderer);
}

void destroyWindow()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    gameIsRunning = initializeWindow();

    while (gameIsRunning)
    {
        processInput();
        update();
        draw();
        SDL_Delay(10);
    }

    destroyWindow();
    return 0;
}
