#include "snake.h"
#include <SDL3/SDL.h>

static SDL_Renderer* renderer = NULL;
static SDL_Window* window = NULL;

int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_Log("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return -1;
    }

    if (TTF_Init() == -1)
    {
        SDL_Log("SDL_ttf could not initialize!\n");
        return -1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Snake Game (SDL3)",
        GRID_SIZE * CELL_SIZE,
        GRID_SIZE * CELL_SIZE,
        0
    );
    if (!window) {
        SDL_Log("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {
        SDL_Log("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        return -1;
    }

    TTF_Font* font = TTF_OpenFont("C:\\WINDOWS\\Fonts\\COURER.FON", 24);
    if (font == NULL) {
        SDL_Log("Failed to load font! Error: %s\n", SDL_GetError());
        return -1;
    }

    Snake snake;
    Food food;
    GameState gameState = { 0, true, false };

    initSnake(&snake);
    initFood(&food, &snake);

    bool isRunning = true;
    while (isRunning)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT || event.key.key == SDLK_ESCAPE)
            {
                isRunning = false;
            }
            else if (event.type == SDL_EVENT_KEY_DOWN)
            {
                if ((gameState.gameOver || gameState.onTitleScreen) && event.key.key == SDLK_SPACE)
                {
                    initSnake(&snake);
                    initFood(&food, &snake);
                    gameState.score = 0;
                    gameState.gameOver = false;
                    gameState.onTitleScreen = false;
                }
                else if (!gameState.gameOver && !gameState.onTitleScreen)
                {
                    switch (event.key.key)
                    {
                    case SDLK_UP:    snake.direction = 0; break;
                    case SDLK_RIGHT:    snake.direction = 1; break;
                    case SDLK_DOWN:    snake.direction = 2; break;
                    case SDLK_LEFT:    snake.direction = 3; break;
                    default:
                        break;
                    }
                }
            }
        }

        if (gameState.gameOver)
        {
            drawGameOver(renderer, font, &gameState);
        }
        else if (gameState.onTitleScreen)
        {
            drawStartScreen(renderer, font);
        }
        else
        {
            moveSnake(&snake);

            if (isCollision(&snake))
            {
                gameState.gameOver = true;
            }

            if (isFoodEaten(&snake, &food))
            {
                snake.length++;
                initFood(&food, &snake);
                gameState.score += 10;
            }


            drawGame(renderer, font, &snake, &food, &gameState);
        }

        SDL_Delay(100);
    }

    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();

    return 0;
}