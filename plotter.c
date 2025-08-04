#include <math.h>
#include <stdio.h>

#include "parser.h"

#define WIDTH 80
#define HEIGHT 25
#define X_MIN 0.0
#define X_MAX (4 * 3.14159265358979323846)
#define Y_MIN -1.0
#define Y_MAX 1.0

static void plotter_draw_point(char screen[HEIGHT][WIDTH], int col, double y);

void plotter_init_screen(char screen[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = '.';
        }
    }
}

void plotter_calculate_points(char screen[HEIGHT][WIDTH], TokenArray* rpn) {
    for (int col = 0; col < WIDTH; col++) {
        double x = X_MIN + col * (X_MAX - X_MIN) / (WIDTH - 1);
        double y = parser_evaluate(rpn, x);
        plotter_draw_point(screen, col, y);
    }
}

void plotter_draw_point(char screen[HEIGHT][WIDTH], int col, double y) {
    if (y >= Y_MIN && y <= Y_MAX) {
        int row = (int)round((Y_MAX - y) * (HEIGHT - 1) / (Y_MAX - Y_MIN));
        if (row >= 0 && row < HEIGHT) {
            screen[row][col] = '*';
        }
    }
}

void plotter_print_screen(char screen[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

void plotter_draw(const char* expr) {
    TokenArray* rpn = parser_parse(expr);
    if (!rpn) {
        printf("n/a\n");
        return;
    }

    char screen[HEIGHT][WIDTH];
    plotter_init_screen(screen);
    plotter_calculate_points(screen, rpn);
    plotter_print_screen(screen);

    parser_free(rpn);
}