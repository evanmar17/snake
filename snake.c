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
        return 1;
    }
    return 0;
}


//Random apple gen
void appleGen(void){
    appleX = rand() % SIZE; //Picks random column
    appleY = rand() % SIZE; //Picks random row

while (onSnake(appleX, appleY) == 1){
appleX = rand() % SIZE; //Trys rand column 
appleY = rand() % SIZE; //Trys rand row
 }

}

