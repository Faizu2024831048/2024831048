#include <SDL2/SDL.h>
#include <cmath>
#include <cstdio>

const int SCREEN_WIDTH = 1080;
const int SCREEN_HEIGHT = 520;
const int MOVING_CIRCLE_RADIUS = 45;
const int PLAYER_CIRCLE_RADIUS = 45;
const int PLAYER_SPEED = 6;
const float MOVING_CIRCLE_SPEED = 10.0f;

struct Circle
{
    float x;
    float y;
    int radius;
};

bool gameIsRunning = false;
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
Circle movingCircle = {0.0f, SCREEN_HEIGHT / 2.0f, MOVING_CIRCLE_RADIUS};
Circle playerCircle = {SCREEN_WIDTH / 2.0f, 0.0f, PLAYER_CIRCLE_RADIUS};
bool hasCollision = false;

bool initializeWindow()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::printf("Error: SDL failed to initialize\nSDL Error: '%s'\n", SDL_GetError());
        return false;
    }

    window = SDL_CreateWindow(
        "Task 103 - Circle Collision",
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

    const Uint8 *keyboardState = SDL_GetKeyboardState(NULL);

    if (keyboardState[SDL_SCANCODE_UP])
    {
        playerCircle.y -= PLAYER_SPEED;
    }
    if (keyboardState[SDL_SCANCODE_DOWN])
    {
        playerCircle.y += PLAYER_SPEED;
    }
    if (keyboardState[SDL_SCANCODE_LEFT])
    {
        playerCircle.x -= PLAYER_SPEED;
    }
    if (keyboardState[SDL_SCANCODE_RIGHT])
    {
        playerCircle.x += PLAYER_SPEED;
    }

    if (playerCircle.x - playerCircle.radius < 0)
    {
        playerCircle.x = static_cast<float>(playerCircle.radius);
    }
    if (playerCircle.x + playerCircle.radius > SCREEN_WIDTH)
    {
        playerCircle.x = static_cast<float>(SCREEN_WIDTH - playerCircle.radius);
    }
    if (playerCircle.y - playerCircle.radius < 0)
    {
        playerCircle.y = static_cast<float>(playerCircle.radius);
    }
    if (playerCircle.y + playerCircle.radius > SCREEN_HEIGHT)
    {
        playerCircle.y = static_cast<float>(SCREEN_HEIGHT - playerCircle.radius);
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

bool circlesCollide(const Circle &first, const Circle &second)
{
    float dx = first.x - second.x;
    float dy = first.y - second.y;
    float distanceSquared = dx * dx + dy * dy;
    float radii = static_cast<float>(first.radius + second.radius);
    return distanceSquared <= radii * radii;
}

void update()
{
    movingCircle.x += MOVING_CIRCLE_SPEED;

    if (movingCircle.x - movingCircle.radius > SCREEN_WIDTH)
    {
        movingCircle.x = static_cast<float>(-movingCircle.radius);
    }

    hasCollision = circlesCollide(movingCircle, playerCircle);
}

void draw()
{
    if (hasCollision)
    {
        SDL_SetRenderDrawColor(renderer, 80, 0, 0, 255);
    }
    else
    {
        SDL_SetRenderDrawColor(renderer, 16, 20, 34, 255);
    }
    SDL_RenderClear(renderer);

    if (hasCollision)
    {
        SDL_SetRenderDrawColor(renderer, 255, 80, 80, 255);
    }
    else
    {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    }
    drawCircle(static_cast<int>(movingCircle.x), static_cast<int>(movingCircle.y), movingCircle.radius);

    if (hasCollision)
    {
        SDL_SetRenderDrawColor(renderer, 255, 220, 0, 255);
    }
    else
    {
        SDL_SetRenderDrawColor(renderer, 90, 200, 255, 255);
    }
    drawCircle(static_cast<int>(playerCircle.x), static_cast<int>(playerCircle.y), playerCircle.radius);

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
        SDL_Delay(16);
    }

    destroyWindow();
    return 0;
}
