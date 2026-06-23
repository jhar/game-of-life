#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
    #include <windows.h>
    #define msleep(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define msleep(ms) usleep((ms) * 1000)
#endif

#define ROWS 20
#define COLS 79

int generation = 0;
int population = 0;
int populationMax = 0;
int populationMin = 0;
int tempGrid[ROWS][COLS];

int getUserInput(void);
void initGrid(int[ROWS][COLS]);
void processGeneration(int[ROWS][COLS]);
int countNeighbors(int[ROWS][COLS], int, int);
void printGrid(int[ROWS][COLS]);

int main(void) {
    srand((unsigned int) time(NULL));

    // hide cursor for cleaner animation
    printf("\033[?25l");

    int grid[ROWS][COLS];
    initGrid(grid);
    printGrid(grid);

    int i, g;
    g = getUserInput();
    for (i = 0; i < g; i++) {
        generation++;
        processGeneration(grid);
        printGrid(grid);
        msleep(100);
    }

    // show cursor again
    printf("\033[?25h");

    return 0;
}

int getUserInput(void) {
    int g;
    printf("Thanks for playing The Game of Life\n");
    printf("How many generations do you want to watch: ");
    fflush(stdout);
    scanf("%d", &g);
    return g;
}

void initGrid(int g[ROWS][COLS]) {
    int i, j, k;
    population = 0;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (i == 0 || i == (ROWS - 1) || j == 0 || j == (COLS - 1)) {
                g[i][j] = -1;   // border
            } else {
                k = rand() % 3;
                if (k == 0) {
                    g[i][j] = 1;
                    population++;
                } else {
                    g[i][j] = 0;
                }
            }
            tempGrid[i][j] = g[i][j];
        }
    }

    processGeneration(g);
}

void processGeneration(int g[ROWS][COLS]) {
    int i, j, neighbors;

    // default next state to current state (so unchanged cells stay valid)
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            tempGrid[i][j] = g[i][j];
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (g[i][j] == -1) {
                continue;
            }

            neighbors = countNeighbors(g, i, j);

            if (g[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                tempGrid[i][j] = 0;
            } else if (g[i][j] == 0 && neighbors == 3) {
                tempGrid[i][j] = 1;
            }
        }
    }

    population = 0;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (g[i][j] == -1) continue;
            g[i][j] = tempGrid[i][j];
            if (g[i][j] == 1) population++;
        }
    }

    if (population > populationMax) {
        populationMax = population;
    }

    if (population < populationMin || populationMin == 0) {
        populationMin = population;
    }
}

int countNeighbors(int g[ROWS][COLS], int x, int y) {
    int n = 0;
    int i, j;

    for (i = x - 1; i <= x + 1; i++) {
        for (j = y - 1; j <= y + 1; j++) {
            if (i == x && j == y) continue;
            if (i <= 0 || i >= ROWS - 1 || j <= 0 || j >= COLS - 1) continue;
            if (g[i][j] != -1) {
                n += g[i][j];
            }
        }
    }

    return n;
}

void printGrid(int g[ROWS][COLS]) {
    // move cursor to top-left and clear screen
    printf("\033[H\033[J");

    printf("Welcome to the Game of Life -- Generation: %d\n", generation);
    printf("Population: %d (MAX: %d MIN: %d)\n", population, populationMax, populationMin);

    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            switch (g[i][j]) {
                case -1: putchar('*'); break;   // border
                case  0: putchar(' '); break;   // dead
                case  1: putchar('O'); break;   // alive
                default: break;
            }
        }
        putchar('\n');
    }

    fflush(stdout);
}
