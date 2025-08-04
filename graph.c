#include <stdio.h>

#include "plotter.h"

#define MAX_EXPR 256

int main() {
    char expr[MAX_EXPR];
    if (fgets(expr, MAX_EXPR, stdin)) {
        int len = 0;
        while (expr[len] != '\0' && expr[len] != '\n') len++;
        expr[len] = '\0';
        plotter_draw(expr);
    }
    return 0;
}