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
    move(0 , i);
    addch('-'); //Creates top border
    
    move(SIZE + 1, i); 
    addch('-'); //Creates bottom border

    move(i, 0); 
    addch('|'); //Creates left border
    
    move(i, SIZE + 1); 
    addch('|'); //Creates right border
}

//Adding snake Head
move(snakeY[0] + 1, snakeX[0] + 1);
addch('O');

//Adding snake body
for (int i = 1; i < length; i++){
move(snakeY[i] + 1, snakeX[i] + 1);
addch('o'); 
}
//Adding apple
move(appleY + 1, appleX + 1);
addch('*');

move(SIZE + 2, 0);
refresh();

}

//Movement section
void Movement(void){
    int headX = snakeX[0];
    int headY = snakeY[0];

//SNAKE MOVEMENT
if(direction == LEFT){
    headX--;
}else if(direction == RIGHT){
    headX++;
}else if( direction == UP){
    headY--;
}else if( direction == DOWN){
    headY++;
}

//Game ends if snake hits wall (Raza)
if(headX < 0 || headX >= SIZE || headY < 0|| headY >= SIZE){
    gameOver = 1;
    return;
}
    int eating = (headX == appleX && headY == appleY);

//Check if snake hits its own body (Raza)
for (int i = 0; i < length - 1; i++){
    if (headX == snakeX[i] && headY == snakeY[i]){
        gameOver = 1;
        return;
    }
}

//Grow snake after eating apple (Raza)
if (eating == 1){
    length++;
    score++;
}

//Makes it so each body segment will follow head movement (Raza)
for (int i = length - 1; i > 0; i--){
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
}

snakeX[0] = headX;
snakeY[0] = headY;

if (length == WIN_LENGTH) {
    won = 1;
} else if (eating ==1) {
    appleGen();
}
}

// Start of curses, reading controls and running the game (Raza)
int main(void) {
    initscr();
    cbreak();
    timeout(0);

    gameSetup();
    Board();

    while (gameOver == 0 && won == 0){
        napms(SPEED);

        int key = getch();
//WASD Keyboard keys as the movement (Raza)
if((key == 'w' || key == 'W') && direction != DOWN){
    direction = UP;
}
else if ((key == 'a' || key == 'A') && direction != RIGHT) {
    direction = LEFT;
}
else if ((key == 's' || key == 'S') && direction != UP) {
        direction = DOWN;
}
else if ((key == 'd' || key == 'D') && direction != LEFT) {
        direction = RIGHT;
}
//Snake Positon Updates(Raza)
    Movement();
//Redrawing of the board after the snake is moving (Raza)
    Board();
}

//CLoses Cursers and restores terminal(Raza)    
endwin(); 

//Display Results(Raza)    
if (won == 1) {
    printf("You win!\n");
}
else {
    printf("Game over!\n");
}

return 0;

}


    

