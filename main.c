/* ==========================================================
   Flappy Bird - CSC103 “Programming Fundamentals” Edition
   ----------------------------------------------------------
   What the code demonstrates            |  Syllabus item(s)
   ----------------------------------------------------------
   - #define macros & std headers        |  Pre-processor
   - Variables, arithmetic, expressions  |  Basics
   - if / if-else / switch               |  Decision making
   - for / while / do-while / break      |  Loops
   - Structures & array-of-structures    |  Structs, arrays
   - Dynamic memory + pointers           |  malloc, pointers
   - Pointer arithmetic & call-by-addr   |  Pointers to structs
   - Character arrays & string.h funcs   |  Strings
   - Bit-wise operators                  |  Bitwise
   - Recursive function                  |  Recursion
   - File I/O (save best score)          |  File handling
   ========================================================== */

#include <stdio.h>      /* printf, putchar, FILE … */
#include <stdlib.h>     /* malloc, free, rand */
#include <time.h>       /* time for RNG seed */
#include <string.h>     /* strcpy, strcat */
#include <conio.h>      /* _kbhit, _getch  (works in Dev-C / Turbo-C) */

/* ---------- Pre-processor constants (topic 7) ---------- */
#define WIDTH        32
#define HEIGHT       16
#define PIPE_GAP     6          /* vertical opening size */
#define PIPE_SPACING 14         /* horizontal distance */
#define PIPE_COUNT   3
#define JUMP_STRENGTH 2
#define TICK_MS      80
#define SCORE_FILE  "score.txt" /* for File I/O demonstration */

#define BIRD_SYM  'O'
#define PIPE_SYM  '#'
#define BORDER_SYM '*'

/* ---------- User-defined structures (topic 5) ---------- */
typedef struct {
    int x, y;
} Point;

typedef struct {
    int x;        /* column position */
    int gapY;     /* centre line of the open gap */
} Pipe;

/* ---------- Global variables ----------------------------- */
Point bird;
Pipe *pipes;                  /* dynamic array (malloc) */
int score        = 0;
int highScore    = 0;
unsigned flags   = 0;         /* will use bitwise ops */

/* ---------- Function prototypes -------------------------- */
void initGame(void);
void drawFrame(void);
void updateWorld(void);
int collision(void);
void loadHighScore(void);
void saveHighScore(void);
void printSlow(const char *);

/* =========================================================
   main() - Entry point of the program
   ========================================================= */
int main(void)
{
    initGame();                          /* Initialize game */
    printSlow("Press SPACE to start…");   /* Recursion demo */
    while (!_kbhit()) ;                  /* Wait for key press */
    (void)_getch();                      /* Clear buffer */

    /* Main game loop */
    while (1) {
        /* Input handling (SPACE = jump, Q = quit) */
        if (_kbhit()) {
            char c = _getch();
            if (c==' ' || c=='w' || c=='W') bird.y -= JUMP_STRENGTH;
            else if (c=='q' || c=='Q')      break;
        }

        updateWorld();    /* Update game world */
        if (collision())  break;  /* Check for collisions */

        drawFrame();      /* Render the game */
        _sleep(TICK_MS);  /* Delay */
    }

    /* Game over: display score and high score */
    if (score > highScore) {
        highScore = score;
        saveHighScore();  /* Save new high score */
        puts("\nNew HIGH SCORE! 🎉");
    }
    printf("Game Over – score: %d   best: %d\n", score, highScore);
    free(pipes);  /* Free dynamically allocated memory */
    return 0;
}

/* =========================================================
   initGame() - Initialize game state
   ========================================================= */
void initGame(void)
{
    srand((unsigned)time(NULL));  /* Initialize random seed */

    /* Allocate memory for pipes */
    pipes = (Pipe *)malloc(sizeof(Pipe) * PIPE_COUNT);
    if (!pipes) {  /* Check for memory allocation error */
        puts("Memory allocation error");
        exit(1);
    }

    /* Initialize bird's starting position */
    bird.x = WIDTH / 4;
    bird.y = HEIGHT / 2;

    /* Initialize pipes */
    for (int i = 0; i < PIPE_COUNT; i++) {
        pipes[i].x    = WIDTH + i * PIPE_SPACING;
        pipes[i].gapY = 4 + rand() % (HEIGHT - 8);
    }

    loadHighScore();  /* Load high score from file */
}

/* =========================================================
   drawFrame() - Render the game frame
   ========================================================= */
void drawFrame(void)
{
    char screen[HEIGHT + 1][WIDTH + 2];  /* 2D array for screen */

    /* Build the screen buffer */
    for (int y = 0; y <= HEIGHT; ++y) {
        for (int x = 0; x <= WIDTH; ++x) {
            char ch = ' ';

            /* Draw borders */
            if (y == 0 || y == HEIGHT || x == 0 || x == WIDTH)
                ch = BORDER_SYM;

            /* Draw pipes */
            for (int i = 0; i < PIPE_COUNT; i++) {
                if (pipes[i].x == x &&
                   (y < pipes[i].gapY - PIPE_GAP/2 ||
                    y > pipes[i].gapY + PIPE_GAP/2))
                    ch = PIPE_SYM;
            }

            /* Draw bird */
            if (x == bird.x && y == bird.y)
                ch = BIRD_SYM;

            screen[y][x] = ch;
        }
        screen[y][WIDTH + 1] = '\0';  /* Null-terminate each row */
    }

    system("cls");  /* Clear screen */
    for (int y = 0; y <= HEIGHT; y++)
        puts(screen[y]);  /* Print each row of screen */
    printf("Score: %d   Best: %d\n", score, highScore);  /* Display score */
}

/* =========================================================
   updateWorld() - Update game world state
   ========================================================= */
void updateWorld(void)
{
    static int frame = 0;  /* Frame counter */

    /* Apply gravity every alternate frame */
    if (frame % 2 == 0)
        bird.y++;

    /* Move pipes left each frame */
    for (int i = 0; i < PIPE_COUNT; i++) {
        pipes[i].x--;

        /* Recycle pipe that leaves screen */
        if (pipes[i].x == 0) {
            pipes[i].x = WIDTH;
            pipes[i].gapY = 4 + rand() % (HEIGHT - 8);
            score++;  /* Increment score when passing a pipe */
        }
    }

    /* Toggle a flag bit when score is even */
    if ((score & 1) == 0)
        flags ^= 1u;

    frame++;  /* Increment frame counter */
}

/* =========================================================
   collision() - Check for collisions (bird hits ground or pipe)
   ========================================================= */
int collision(void)
{
    /* Check if bird hits ground or ceiling */
    if (bird.y <= 1 || bird.y >= HEIGHT - 1)
        return 1;

    /* Check if bird hits any pipe */
    for (int i = 0; i < PIPE_COUNT; i++) {
        if (bird.x == pipes[i].x &&
           (bird.y < pipes[i].gapY - PIPE_GAP/2 ||
            bird.y > pipes[i].gapY + PIPE_GAP/2))
            return 1;
    }

    return 0;  /* No collision */
}

/* =========================================================
   loadHighScore() - Load high score from file
   ========================================================= */
void loadHighScore(void)
{
    FILE *fp = fopen(SCORE_FILE, "r");  /* Open file for reading */
    if (fp) {
        fscanf(fp, "%d", &highScore);  /* Read high score */
        fclose(fp);  /* Close file */
    }
}

/* =========================================================
   saveHighScore() - Save high score to file
   ========================================================= */
void saveHighScore(void)
{
    FILE *fp = fopen(SCORE_FILE, "w");  /* Open file for writing */
    if (fp) {
        fprintf(fp, "%d", highScore);  /* Write high score */
        fclose(fp);  /* Close file */
    }
}

/* =========================================================
   printSlow() - Recursive function to print message slowly
   ========================================================= */
void printSlow(const char *s)
{
    if (*s) {
        putchar(*s);         /* Print current character */
        printSlow(s + 1);    /* Recursively print next character */
    }
}
