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

//Game general setup for movement
#define LEFT 0 
#define RIGHT 1
#define UP 2
#define DOWN 3

void gameSetup(void){ //Creating start points for game
    length = 3; //start length = 3
    direction = RIGHT; //direction starts at right
    score = 0; //score starts at 0
    gameOver = 0; 
    won = 0;

for (int i = 0; i < length; i++){ //For loop for the body of snake
snakeX[i] = SIZE / 2 - i; //Segment gets placed on left
snakeY[i] = SIZE / 2; //All segments are together
}
appleGen(); //Apple gets placed after snake gets initialized 


}

//Adding the border
void Board(void){
    clear();


//Creating the boarder
for (int i = 0; i < SIZE + 2; i++){
    move(0 , i); //Moves mouse along top border
    addch('-'); //Adds - to top row for top border
    
    move(SIZE + 1, i); //Moves mouse along bottom border
    addch('-'); //Adds - to create bottom border

    move(i, 0); //Moves mouse on left side border
    addch('|'); //Creates left border with |
    
    move(i, SIZE + 1); //Moves mouse on right side border
    addch('|'); //Creates right border with |



move(snakeY[0] + 1, snakeX[0] + 1);
addch('O');

for (int i = 1; i < length; i++){
move(snakeY[i] + 1, snakeX[i] + 1);
addch('o'); //Creates body segment


move(appleY + 1, appleX + 1); //Moves mouse to apple
addch('*'); //Creates apple character *
}

refresh();

}



