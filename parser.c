#include "parser.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Вспомогательные функции объявлены в начале */
static int get_operator_priority(char op);
static TokenArray* token_array_create(void);
static void token_array_add(TokenArray* arr, Token* t);
static void parser_process_operator(Token* t, Stack* s, TokenArray* out);
static int parser_process_parenthesis(Stack* s, TokenArray* out);
static int parser_process_remaining(Stack* s, TokenArray* out);
static void parser_cleanup(Lexer* l, Stack* s, TokenArray* out, Token* t);
static void parser_process_value(Stack* s, Token* t, double x);
static int parser_process_operation(Stack* s, Token* t);
static double parser_calculate(Token* t, double* a, double* b);
static double parser_get_result(Stack* s);

int get_operator_priority(char op) {
    if (op == '^') return 4;
    if (op == '*' || op == '/') return 3;
    if (op == '+' || op == '-') return 2;
    return 0;
}

TokenArray* token_array_create() {
    TokenArray* arr = malloc(sizeof(TokenArray));
    arr->tokens = malloc(16 * sizeof(Token*));
    arr->count = 0;
    arr->capacity = 16;
    return arr;
}

void token_array_add(TokenArray* arr, Token* t) {
    if (arr->count >= arr->capacity) {
        arr->capacity *= 2;
        arr->tokens = realloc(arr->tokens, arr->capacity * sizeof(Token*));
    }
    arr->tokens[arr->count++] = t;
}

void parser_process_operator(Token* t, Stack* s, TokenArray* out) {
    while (!stack_is_empty(s)) {
        Token* top = stack_peek(s);
        if (top->type != TOKEN_OP && top->type != TOKEN_FUNC) break;
        if (get_operator_priority(t->value[0]) <= get_operator_priority(top->value[0]))
            token_array_add(out, stack_pop(s));
        else
            break;
    }
    stack_push(s, t);
}

int parser_process_parenthesis(Stack* s, TokenArray* out) {
    int found = 0;
    while (!stack_is_empty(s)) {
        Token* top = stack_pop(s);
        if (top->type == TOKEN_LPAR) {
            found = 1;
            token_free(top);
            break;
        }
        token_array_add(out, top);
    }
    return found;
}

int parser_process_remaining(Stack* s, TokenArray* out) {
    while (!stack_is_empty(s)) {
        Token* top = stack_pop(s);
        if (top->type == TOKEN_LPAR || top->type == TOKEN_RPAR) {
            token_free(top);
            return 0;
        }
        token_array_add(out, top);
    }
    return 1;
}

void parser_cleanup(Lexer* l, Stack* s, TokenArray* out, Token* t) {
    if (t) token_free(t);
    lexer_free(l);
    stack_free(s);
    parser_free(out);
}

TokenArray* parser_parse(const char* input) {
    Lexer* l = lexer_create(input);
    Stack* s = stack_create(64);
    TokenArray* out = token_array_create();
    Token* t;

    while ((t = lexer_next_token(l))->type != -1) {
        if (t->type == TOKEN_NUM || t->type == TOKEN_VAR) {
            token_array_add(out, t);
        } else if (t->type == TOKEN_FUNC) {
            stack_push(s, t);
        } else if (t->type == TOKEN_OP) {
            parser_process_operator(t, s, out);
        } else if (t->type == TOKEN_LPAR) {
            stack_push(s, t);
        } else if (t->type == TOKEN_RPAR) {
            if (!parser_process_parenthesis(s, out)) {
                parser_cleanup(l, s, out, t);
                return NULL;
            }
            token_free(t);
        }
    }

    if (!parser_process_remaining(s, out)) {
        parser_cleanup(l, s, out, NULL);
        return NULL;
    }

    lexer_free(l);
    stack_free(s);
    return out;
}

void parser_process_value(Stack* s, Token* t, double x) {
    double* num = malloc(sizeof(double));
    *num = (t->type == TOKEN_NUM) ? atof(t->value) : x;
    stack_push(s, num);
}

int parser_process_operation(Stack* s, Token* t) {
    double* a = stack_pop(s);
    if (!a) return 0;

    double* b = NULL;
    if (t->type == TOKEN_OP && strcmp(t->value, "~")) {
        b = stack_pop(s);
        if (!b) {
            free(a);
            return 0;
        }
    }

    double res = parser_calculate(t, a, b);
    free(a);
    if (b) free(b);

    double* r = malloc(sizeof(double));
    *r = res;
    stack_push(s, r);
    return 1;
}

double parser_calculate(Token* t, double* a, double* b) {
    if (t->type == TOKEN_OP) {
        if (strcmp(t->value, "+") == 0) return *b + *a;
        if (strcmp(t->value, "-") == 0) return *b - *a;
        if (strcmp(t->value, "*") == 0) return *b * *a;
        if (strcmp(t->value, "/") == 0) return *b / *a;
        if (strcmp(t->value, "^") == 0) return pow(*b, *a);
    } else {
        if (strcmp(t->value, "sin") == 0) return sin(*a);
        if (strcmp(t->value, "cos") == 0) return cos(*a);
        if (strcmp(t->value, "tan") == 0) return tan(*a);
        if (strcmp(t->value, "sqrt") == 0) return sqrt(*a);
        if (strcmp(t->value, "log") == 0) return log(*a);
        if (strcmp(t->value, "exp") == 0) return exp(*a);
    }
    return 0;
}

double parser_get_result(Stack* s) {
    if (stack_is_empty(s)) return NAN;
    double* result = stack_pop(s);
    double final = *result;
    free(result);
    return final;
}

double parser_evaluate(TokenArray* rpn, double x) {
    Stack* s = stack_create(rpn->count);
    for (int i = 0; i < rpn->count; i++) {
        Token* t = rpn->tokens[i];
        if (t->type == TOKEN_NUM || t->type == TOKEN_VAR) {
            parser_process_value(s, t, x);
        } else if (t->type == TOKEN_OP || t->type == TOKEN_FUNC) {
            if (!parser_process_operation(s, t)) {
                stack_free(s);
                return NAN;
            }
        }
    }
    double result = parser_get_result(s);
    stack_free(s);
    return result;
}

void parser_free(TokenArray* rpn) {
    if (rpn) {
        for (int i = 0; i < rpn->count; i++) token_free(rpn->tokens[i]);
        free(rpn->tokens);
        free(rpn);
    }
}