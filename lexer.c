#include "lexer.h"

#include <stdlib.h>
#include <string.h>

Token* token_create(int type, const char* val) {
    Token* t = malloc(sizeof(Token));
    t->type = type;
    t->value = malloc(strlen(val) + 1);
    strcpy(t->value, val);
    return t;
}

void token_free(Token* t) {
    if (t) {
        free(t->value);
        free(t);
    }
}

Lexer* lexer_create(const char* input) {
    Lexer* l = malloc(sizeof(Lexer));
    l->input = input;
    l->pos = 0;
    return l;
}

int is_operator(char c) { return c == '+' || c == '-' || c == '*' || c == '/' || c == '^'; }

Token* lexer_process_number(Lexer* l) {
    int start = l->pos;
    while (l->input[l->pos] >= '0' && l->input[l->pos] <= '9') l->pos++;
    if (l->input[l->pos] == '.') l->pos++;
    while (l->input[l->pos] >= '0' && l->input[l->pos] <= '9') l->pos++;
    char num[32] = {0};
    strncpy(num, l->input + start, l->pos - start);
    return token_create(TOKEN_NUM, num);
}

Token* lexer_process_operator(Lexer* l) {
    char op[2] = {l->input[l->pos++], '\0'};
    return token_create(TOKEN_OP, op);
}

Token* lexer_process_function(Lexer* l) {
    char func[4] = {0};
    for (int i = 0; i < 3 && l->input[l->pos] >= 'a' && l->input[l->pos] <= 'z'; i++)
        func[i] = l->input[l->pos++];
    return token_create(TOKEN_FUNC, func);
}

Token* lexer_next_token(Lexer* l) {
    while (l->input[l->pos] == ' ') l->pos++;
    if (l->input[l->pos] == '\0') return token_create(-1, "");

    char c = l->input[l->pos];
    if (c >= '0' && c <= '9') return lexer_process_number(l);
    if (c == 'x') {
        l->pos++;
        return token_create(TOKEN_VAR, "x");
    }
    if (is_operator(c)) return lexer_process_operator(l);
    if (c == '(') {
        l->pos++;
        return token_create(TOKEN_LPAR, "(");
    }
    if (c == ')') {
        l->pos++;
        return token_create(TOKEN_RPAR, ")");
    }
    if (c >= 'a' && c <= 'z') return lexer_process_function(l);
    return token_create(-1, "");
}

void lexer_free(Lexer* l) { free(l); }