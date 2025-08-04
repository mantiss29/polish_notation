#ifndef LEXER_H
#define LEXER_H

#define TOKEN_NUM 0
#define TOKEN_VAR 1
#define TOKEN_OP 2
#define TOKEN_FUNC 3
#define TOKEN_LPAR 4
#define TOKEN_RPAR 5

typedef struct {
    int type;
    char* value;
} Token;

typedef struct {
    const char* input;
    int pos;
} Lexer;

Token* token_create(int type, const char* val);
void token_free(Token* t);
Lexer* lexer_create(const char* input);
Token* lexer_next_token(Lexer* l);
void lexer_free(Lexer* l);

#endif