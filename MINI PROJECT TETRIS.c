#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

int board[HEIGHT][WIDTH] = {0};
int score = 0;

int shapes[7][4][4] = {
 {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
 {{0,1,1,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},
 {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
 {{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
 {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
 {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
 {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}}
};

int shape[4][4];
int posX, posY;

void hideCursor() {
 CONSOLE_CURSOR_INFO info;
 info.dwSize = 1;
 info.bVisible = FALSE;
 SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void moveTop() {
 COORD c = {0,0};
 SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void draw() {
 moveTop();
 for(int i = 0; i < HEIGHT; i++) {
  for(int j = 0; j < WIDTH; j++) {
   int block = board[i][j];
   for(int a = 0; a < 4; a++)
    for(int b = 0; b < 4; b++)
     if(shape[a][b] && i == posY + a && j == posX + b)
      block = 1;
   printf(block ? "[]" : " ");
  }
  printf("\n");
 }
 printf("\nScore: %d\n", score);
}

int collision(int x, int y){
 for(int i = 0; i < 4; i++) {
  for(int j = 0; j < 4; j++) {
   if(shape[i][j]) {
    if(y+i >= HEIGHT || x+j < 0 || x+j >= WIDTH)
     return 1;
    if(board[y+i][x+j])
     return 1;
   }
  }
 }
 return 0;
}

void merge(){
 for(int i = 0; i < 4; i++)
  for(int j = 0; j < 4; j++)
   if(shape[i][j])
    board[posY+i][posX+j] = 1;
}

void clearRows(){
 for(int i = 0; i < HEIGHT; i++) {
  int full = 1;
  for(int j = 0; j < WIDTH; j++)
   if(board[i][j] == 0)
    full = 0;
  if(full) {
   score += 100;
   for(int k = i; k > 0; k--)
    for(int j = 0; j < WIDTH; j++)
     board[k][j] = board[k-1][j];
  }
 }
}

void rotate(){
 int temp[4][4];
 int backup[4][4];

 for(int i = 0; i < 4; i++)
  for(int j = 0; j < 4; j++)
   backup[i][j] = shape[i][j];

 for(int i = 0; i < 4; i++)
  for(int j = 0; j < 4; j++)
   temp[i][j] = shape[3-j][i];

 for(int i = 0; i < 4; i++)
  for(int j = 0; j < 4; j++)
   shape[i][j] = temp[i][j];

 if(collision(posX,posY))
  for(int i = 0; i < 4; i++)
   for(int j = 0; j < 4; j++)
    shape[i][j] = backup[i][j];
}

void newShape(){
 int type = rand() % 7;
 for(int i = 0; i < 4; i++)
  for(int j = 0; j < 4; j++)
   shape[i][j] = shapes[type][i][j];

 posX = WIDTH/2 - 2;
 posY = 0;
}

int main(){
 srand(time(0));
 system("cls");

 hideCursor();
 newShape();

 DWORD lastFall = GetTickCount();
 int fallSpeed = 800;

 while(1){
  draw();
  Sleep(30);

  if(_kbhit()){
   int key = _getch();

   if(key == 27)
    break;

   if(key == 224){
    key = _getch();
    if(key == 75 && !collision(posX-1,posY)) posX--;
    if(key == 77 && !collision(posX+1,posY)) posX++;
    if(key == 80 && !collision(posX,posY+1)) posY++;
    if(key == 72) rotate();
   }
  }

  if(GetTickCount() - lastFall > fallSpeed){
   if(!collision(posX,posY+1))
    posY++;
   else{
    merge();
    clearRows();
    newShape();

    if(collision(posX,posY)){
     printf("GAME OVER\n");
     break;
    }
   }
   lastFall = GetTickCount();
  }
 }

 return 0;
}