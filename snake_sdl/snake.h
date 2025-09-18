#ifndef SNAKE_H
#define SNAKE_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#define GRID_SIZE 25
#define CELL_SIZE 30

typedef struct
{
    int x, y;
} Point;

typedef struct
{
    Point body[GRID_SIZE * GRID_SIZE];
    size_t length;
    int direction;
} Snake;

typedef struct
{
    Point position;
} Food;

typedef struct
{
    int score;
    bool onTitleScreen;
    bool gameOver;
} GameState;


void initSnake(Snake*);
int isFoodOnSnake(const Food*, const Snake*);
void initFood(Food*, const Snake*);
void moveSnake(Snake*);
bool isCollision(const Snake*);
int isFoodEaten(const Snake*, const Food*);
void drawGame(SDL_Renderer*, TTF_Font*, const Snake*, const Food*, GameState*);
void drawGameOver(SDL_Renderer*, TTF_Font*, const GameState*);
void drawStartScreen(SDL_Renderer*, TTF_Font*);

#endif //SNAKE_H