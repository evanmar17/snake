#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Game settings
#define SIZE 22 //Rows and columns that are made with border
#define WIN_LENGTH 44 //Win amount to win 
#define SPEED 170 //Speed our snake is set at in ms

//Movement directions mapping
#define LEFT 0 
#define RIGHT 1
#define UP 2
#define DOWN 3

int snakeX[WIN_LENGTH], snakeY[WIN_LENGTH]; //Column x and row y
int length; //Current segment count including head
int direction; //Direction snake is moving
int appleX; //Apples column
int appleY;//Apples row
int score; //Current number of apples eaten
int gameOver; //When snake collides gameOver = 1
 int won; //Gets set to 1 when snake wins

//If snake is in square (x,y) it gets set 1 otherwise returns 0 if nothing is in it (Evan)
int onSnake(int x, int y) {
    for (int i = 0; i < length; i++) {//Checks length of snake
        if (snakeX[i] == x && snakeY[i] == y) {// If this matches it means the snake occupies the row and column
            return 1;
        }
    }

    return 0;
}

//Adds a random apple gen(Evan)
void appleGen(void) {
    appleX = rand() % SIZE; //Picks rand column
    appleY = rand() % SIZE; //Picks rand row

    while (onSnake(appleX, appleY) == 1) { //If snake is in row and column it will keep trying new sections to place
        appleX = rand() % SIZE;
        appleY = rand() % SIZE;
    }
}

//Start criteria for game (Evan)
void gameSetup(void) {
    length = 3; //Snake starts at 3 length
    direction = RIGHT; //Direction is set to start going right
    score = 0; //Score set to 0 since no apples eaten yet
    gameOver = 0; //Snake has not failed yet
    won = 0; //Set to zero until it hits criteria to win

    //Head and body start positions SIZE = 22
    for (int i = 0; i < length; i++) {
        snakeX[i] = SIZE / 2 - i; //Column 11 start and body gets placed on left side column per length piece 
        snakeY[i] = SIZE / 2; //All 3 length pieces start on row 11
    }

    appleGen(); //Apple spawns when game starts
}

//Board settings for terminal (Evan)
void Board(void) {
    clear(); //Wipes old board when program restarts

    // Draw all sides of border
    for (int i = 0; i < SIZE + 2; i++) { //22 rows and columns in total
        move(0, i); //Column i on top
        addch('-'); //Places - on top row to make border

        move(SIZE + 1, i); //Column i bottom row
        addch('-'); //Same format and places - on bottom to create border

        move(i, 0); //Leftmost column of i
        addch('|'); //Goes down to bottom and places | for left border

        move(i, SIZE + 1);//Rightmost column i
        addch('|');// Same thing as leftmost but for right border
    }

//Draws snake head with a O at 0, and adds 1 to skip the top border
move(snakeY[0] + 1, snakeX[0] + 1);
addch('O');

//Starts at 1 to place body since 0 is the head start point
for (int i = 1; i < length; i++){
move(snakeY[i] + 1, snakeX[i] + 1); //Goes to body part row and column
addch('o'); //Adds a o for body part
}
//Adding apple
move(appleY + 1, appleX + 1);//Goes to apple row and column
addch('*'); //Places a * to make our "Apple"

move(SIZE + 2, 0); //Moves cursor below board 
refresh(); //Refreshes board 

}

//Movement(Evan)
void Movement(void){
    int headX = snakeX[0]; //Heads current column
    int headY = snakeY[0]; //Heads current row

//Snake Movement
if(direction == LEFT){
    headX--; //head moves to left column
}else if(direction == RIGHT){
    headX++; //head moves to right column
}else if( direction == UP){
    headY--; //head moves up row
}else if( direction == DOWN){
    headY++; //head moves to down row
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
    srand(time(NULL));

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


    
