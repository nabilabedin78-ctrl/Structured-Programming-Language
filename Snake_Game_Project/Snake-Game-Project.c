#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
 #include <conio.h>
 #include <windows.h>
#else
 #include <unistd.h>
 #include <termios.h>
 #include <fcntl.h>
#endif

#define WIDTH 40
#define HEIGHT 20

int gameOver;
int x, y, fruitX, fruitY, score;
int tailX[100], tailY[100];
int nTail;

enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
enum eDirection dir;

int my_kbhit(void) {
#ifdef _WIN32
 return _kbhit();
#else
  struct termios oldt, newt;
    int ch, oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if (ch != EOF) {
     ungetc(ch, stdin);
     return 1;
    }
    return 0;
#endif
}
char my_getch(void) {
#ifdef _WIN32
 return _getch();
#else
  struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}
void my_sleep(int milliseconds) {
#ifdef _WIN32
 Sleep(milliseconds);
#else
    usleep(milliseconds * 1000);
#endif
}

void clear_screen() {
#ifdef _WIN32
system("cls");
#else
 system("clear");
#endif
}

void reset_cursor() {
#ifdef _WIN32
   COORD coord = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
    printf("\033[H");
#endif
}
void Setup() {
    gameOver = 0;
    dir = STOP;
    x = WIDTH / 2;
    y = HEIGHT / 2;
    srand(time(NULL));
    fruitX = rand() % (WIDTH - 2) + 1;
    fruitY = rand() % (HEIGHT - 2) + 1;
    score = 0;
    nTail = 0;
}
void Draw() {
    reset_cursor();
    for (int i = 0; i < WIDTH; i++) printf("#");
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
     for (int j = 0; j < WIDTH; j++) {
        if (j == 0) printf("#");
         if (i == y && j == x)
          printf("O");
            else if (i == fruitY && j == fruitX)
             printf("F");
            else {
                int printTail = 0;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        printf("o");
                        printTail = 1;
                    }
                }
        if (!printTail) {
            if (j == WIDTH - 1) printf("#");
            else printf(" ");
            }
          }
      }
      printf("\n");
    }
 for (int i = 0; i < WIDTH; i++) printf("#");
    printf("\n\nScore: %d\n", score);
    printf("Controls: W (Up), S (Down), A (Left), D (Right) | Press X to Quit\n");
}
void Input() {
 if (my_kbhit()) {
    switch (my_getch()) {
        case 'a': case 'A':
             if (dir != RIGHT) dir = LEFT;
             break;
            case 'd': case 'D':
             if (dir != LEFT) dir = RIGHT;
             break;
            case 'w': case 'W':
              if (dir != DOWN) dir = UP;
             break;
            case 's': case 'S':
             if (dir != UP) dir = DOWN;
             break;
            case 'x': case 'X':
            gameOver = 1;
             break;
        }
    }
}
void Logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;
   for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    switch (dir) {
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case UP:    y--; break;
        case DOWN:  y++; break;
        default: break;
    }
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        gameOver = 1;
    for (int i = 0; i < nTail; i++) {
        if (tailX[i] == x && tailY[i] == y)
            gameOver = 1;
    }
    if (x == fruitX && y == fruitY) {
        score += 10;
        nTail++;
        fruitX = rand() % (WIDTH - 2) + 1;
        fruitY = rand() % (HEIGHT - 2) + 1;
    }
}
 int main() {
    Setup();
    clear_screen();
  while (!gameOver) {
        Draw();
        Input();
        Logic();
        my_sleep(100);
    }
  clear_screen();
    printf("\n\n=================================\n");
    printf("   GAME OVER! Your Score: %d\n", score);
    printf("=================================\n\n");
   return 0;
}
