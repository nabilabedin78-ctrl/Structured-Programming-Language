#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
 #include <conio.h>
 #include <windows.h>
 #define SLEEP(ms) Sleep(ms)
 #define CLEAR() system("cls")
#else
 #include <unistd.h>
 #include <termios.h>
 #define SLEEP(ms) usleep((ms) * 1000)
 #define CLEAR() system("clear")
#endif

#define W 35
#define H 22

char getKey() {
#ifdef _WIN32
 return _kbhit() ? _getch() : 0;
#else
    struct termios oldt, newt;
    char ch = 0;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    newt.c_cc[VMIN] = 0;
    newt.c_cc[VTIME] = 0;
    tcsetattr(0, TCSANOW, &newt);
    read(0, &ch, 1);
    tcsetattr(0, TCSANOW, &oldt);
    return ch;
#endif
}

int main() {
int x = W / 2, y = H / 2;
int tx[1000] = {x-1, x-2, x-3}, ty[1000] = {y, y, y}, len = 3;
int score = 0, over = 0;

    char dir = 'd';
    srand(time(NULL));
    int fx = rand() % W, fy = rand() % H;

    CLEAR();
    printf("\033[?25l");
    while (!over) {
        CLEAR();
        for (int i = 0; i < W + 2; i++) printf("\033[1;34m##  \033[0m");
        printf("\n");
        for (int i = 0; i < H; i++) {
            printf("\033[1;34m##  \033[0m");
         for (int j = 0; j < W; j++) {
              int body = 0;
               for (int k = 0; k < len; k++)
                 if (tx[k] == j && ty[k] == i) body = 1;

                if (i == y && j == x)           printf("\033[1;32mO \033[0m");
                else if (body)                  printf("\033[0;32mo \033[0m");
                else if (i == fy && j == fx)    printf("\033[1;31m* \033[0m");
                else                         printf("  ");
            }
            printf("\033[1;34m##  \033[0m\n");
        }
        for (int i = 0; i < W + 2; i++) printf("\033[1;34m##  \033[0m");
            printf("\n Score: \033[1;33m%d\033[0m | Move: W/A/S/D | Quit: X\n", score);
        char key = getKey();
        if ((key == 'a' || key == 'A') && dir != 'd') dir = 'a';
        if ((key == 'd' || key == 'D') && dir != 'a') dir = 'd';
        if ((key == 'w' || key == 'W') && dir != 's') dir = 'w';
        if ((key == 's' || key == 'S') && dir != 'w') dir = 's';
        if (key == 'x' || key == 'X') break;
        if (dir != 0) {
            for (int i = len; i > 0; i--) {
                tx[i] = tx[i - 1];
                ty[i] = ty[i - 1];
            }
            tx[0] = x;
            ty[0] = y;

            if (dir == 'a') x--;
            if (dir == 'd') x++;
            if (dir == 'w') y--;
            if (dir == 's') y++;

            if (x < 0 || x >= W || y < 0 || y >= H) over = 1;
            for (int i = 0; i < len; i++)
             if (tx[i] == x && ty[i] == y) over = 1;

            if (x == fx && y == fy) {
                score += 10;
                len++;
                fx = rand() % W;
                fy = rand() % H;
            }
        }
        SLEEP(110);
    }
    printf("\033[?25h");
    CLEAR();
    printf("\n\033[1;31mGAME OVER!\033[0m Your Score: \033[1;33m%d\033[0m\n\n", score);
    return 0;
}

