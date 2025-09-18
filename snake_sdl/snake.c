#include "snake.h"


void initSnake(Snake* snake)
{
    snake->length = 3;
    for (int i = 0; i < snake->length; i++)
    {
        snake->body[i].x = GRID_SIZE / 2 - i;
        snake->body[i].y = GRID_SIZE / 2;
    }

    snake->direction = 1; // to left
}

int isFoodOnSnake(const Food* food, const Snake* snake) {
    for (int i = 0; i < snake->length; i++) {
        if (food->position.x == snake->body[i].x &&
            food->position.y == snake->body[i].y) {
            return 1; // Еда на змейке
        }
    }
    return 0; // Еды на змейке нет
}

void initFood(Food* food, const Snake* snake)
{
    srand((unsigned int)time(NULL));
    do
    {
        food->position.x = rand() % GRID_SIZE;
        food->position.y = rand() % GRID_SIZE;
    } while (isFoodOnSnake(food, snake));
}

void moveSnake(Snake* snake)
{
    for (int i = snake->length - 1; i > 0; i--)
    {
        snake->body[i] = snake->body[i - 1];
    }

    switch (snake->direction)
    {
    case 0: snake->body[0].y--; break;
    case 1: snake->body[0].x++; break;
    case 2: snake->body[0].y++; break;
    case 3: snake->body[0].x--; break;
    default:
        break;
    }
}

bool isCollision(const Snake* snake)
{
    // Столкновение со стенками
    if (snake->body[0].x < 0 || snake->body[0].x >= GRID_SIZE
        || snake->body[0].y < 0 || snake->body[0].y >= GRID_SIZE)
    {
        return true;
    }
    // Столкновение с собой
    for (int i = 1; i < snake->length; i++)
    {
        if (snake->body[0].x == snake->body[i].x && snake->body[0].y == snake->body[i].y)
        {
            return true;
        }

    }

    return false;
}

int isFoodEaten(const Snake* snake, const Food* food)
{
    return (snake->body[0].x == food->position.x && snake->body[0].y == food->position.y);
}

void drawGame(SDL_Renderer* renderer, TTF_Font* font, const Snake* snake, const Food* food, const GameState* gameState)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Отрисовка змеи
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    for (size_t i = 0; i < snake->length; i++)
    {
        SDL_FRect rect = {
            snake->body[i].x * CELL_SIZE,
            snake->body[i].y * CELL_SIZE,
            CELL_SIZE, CELL_SIZE
        };
        SDL_RenderFillRect(renderer, &rect);
    }

    // Отрисовка еды
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_FRect foodRect = {
        food->position.x * CELL_SIZE,
        food->position.y * CELL_SIZE,
        CELL_SIZE, CELL_SIZE
    };
    SDL_RenderFillRect(renderer, &foodRect);

    // Отрисовка счета
    char scoreText[32];
    snprintf(scoreText, sizeof(scoreText), "Score: %d", gameState->score);
    SDL_Color textColor = { 255, 255, 255, 255 };
    SDL_Surface* textSurface = TTF_RenderText_Solid(font, scoreText, SDL_strlen(scoreText), textColor);
    if (!textSurface) {
        SDL_Log("Unable to render text surface! SDL_ttf Error: %s\n", SDL_GetError());
        return -1;
    }
    SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    if (!textTexture) {
        SDL_Log("Unable to create texture from rendered text! SDL Error: %s\n", SDL_GetError());
        return -1;
    }

    SDL_FRect textRect = { 10, 10, (float)textSurface->w, (float)textSurface->h };
    SDL_RenderTexture(renderer, textTexture, NULL, &textRect);

    SDL_DestroyTexture(textTexture);
    SDL_DestroySurface(textSurface);

    SDL_RenderPresent(renderer);
}

void drawGameOver(SDL_Renderer* renderer, TTF_Font* font, const GameState* gameState)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    char gameOverText[64];
    snprintf(gameOverText, sizeof(gameOverText), "Game Over! Score: %d", gameState->score);
    SDL_Color textColor = { 255, 255, 255, 255 };
    SDL_Surface* textSurface = TTF_RenderText_Solid(font, gameOverText, SDL_strlen(gameOverText), textColor);
    if (textSurface == NULL)
    {
        SDL_Log("Unable to render text surface! SDL_ttf Error: %s\n", SDL_GetError());
        return;
    }

    SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    if (textTexture == NULL) {
        SDL_Log("Unable to create texture from rendered text! SDL Error: %s\n", SDL_GetError());
        SDL_DestroySurface(textSurface);
        return;
    }

    SDL_FRect textRect = {
        (GRID_SIZE * CELL_SIZE - textSurface->w) / 2 - 60,
        (GRID_SIZE * CELL_SIZE - textSurface->h) / 2 - 10,
        (float)textSurface->w, (float)textSurface->h
    };
    SDL_RenderTexture(renderer, textTexture, NULL, &textRect);

    // Отрисовка сообщения "Press SPACE to restart"
    char restartText[] = "Press SPACE to restart Or ESC to exit";
    textSurface = TTF_RenderText_Solid(font, restartText, SDL_strlen(restartText), textColor);
    if (textSurface == NULL) {
        SDL_Log("Unable to render text surface! SDL_ttf Error: %s\n", SDL_GetError());
        SDL_DestroyTexture(textTexture);
        return;
    }

    SDL_Texture* restartTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    if (restartTexture == NULL) {
        SDL_Log("Unable to create texture from rendered text! SDL Error: %s\n", SDL_GetError());
        SDL_DestroySurface(textSurface);
        SDL_DestroyTexture(textTexture);
        return;
    }

    textRect.y += textSurface->h + 10;
    textRect.w = (float)textSurface->w;
    textRect.h = (float)textSurface->h;
    SDL_RenderTexture(renderer, restartTexture, NULL, &textRect);

    SDL_DestroyTexture(textTexture);
    SDL_DestroyTexture(restartTexture);
    SDL_DestroySurface(textSurface);

    SDL_RenderPresent(renderer);
}

void drawStartScreen(SDL_Renderer* renderer, TTF_Font* font)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Название игры 
    char title[] = "Snake the game";
    SDL_Color textColor = { 0, 255, 0, 255 };
    SDL_Surface* textSurface = TTF_RenderText_Solid(font, title, SDL_strlen(title), textColor);
    if (textSurface == NULL)
    {
        SDL_Log("Unable to render text surface! SDL_ttf Error: %s\n", SDL_GetError());
        return;
    }

    SDL_Texture* titleTextTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    if (titleTextTexture == NULL) {
        SDL_Log("Unable to create texture from rendered text! SDL Error: %s\n", SDL_GetError());
        SDL_DestroySurface(textSurface);
        return;
    }

    SDL_FRect textRect = {
        (GRID_SIZE * CELL_SIZE - textSurface->w) / 2 - 20,
        (GRID_SIZE * CELL_SIZE - textSurface->h) / 2 - 10,
        (float)textSurface->w, (float)textSurface->h
    };
    SDL_RenderTexture(renderer, titleTextTexture, NULL, &textRect);

    // Отрисовка сообщения Press SPACE to star
    char startScreenText[] = "Press SPACE to start";
    textColor.a = 255;
    textColor.b = 255;
    textColor.g = 255;
    textColor.r = 255;
    textSurface = TTF_RenderText_Solid(font, startScreenText, SDL_strlen(startScreenText), textColor);
    if (textSurface == NULL) {
        SDL_Log("Unable to render text surface! SDL_ttf Error: %s\n", SDL_GetError());
        SDL_DestroyTexture(titleTextTexture);
        return;
    }

    SDL_Texture* startScreenTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    if (startScreenTexture == NULL) {
        SDL_Log("Unable to create texture from rendered text! SDL Error: %s\n", SDL_GetError());
        SDL_DestroySurface(textSurface);
        SDL_DestroyTexture(titleTextTexture);
        return;
    }

    textRect.y += textSurface->h + 10;
    textRect.w = (float)textSurface->w;
    textRect.h = (float)textSurface->h;
    SDL_RenderTexture(renderer, startScreenTexture, NULL, &textRect);

    SDL_DestroyTexture(titleTextTexture);
    SDL_DestroyTexture(startScreenTexture);
    SDL_DestroySurface(textSurface);

    SDL_RenderPresent(renderer);
}