#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "stack.h"

typedef struct {
    Token** tokens;
    int count;
    int capacity;
} TokenArray;

TokenArray* parser_parse(const char* input);
double parser_evaluate(TokenArray* rpn, double x);
void parser_free(TokenArray* rpn);

#endif