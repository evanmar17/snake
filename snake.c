#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define WIN_LENGTH 40
#define SPEED 170 

int snakeX[400], snakeY[400];
int length, direction, appleX, appleY;
int score, gameOver, won;

//Checks if square contains the snake
int onSnake(int x, int y) {
    for(int i = 0; i < length; i++){
        if(snakeX[i]== x && snakeY[i]==y)
        retutn 1;
    }
    return 0;
}
