#include "stack.h"

#include <stdlib.h>

Stack* stack_create(int size) {
    Stack* s = malloc(sizeof(Stack));
    s->data = malloc(size * sizeof(void*));
    s->top = -1;
    s->capacity = size;
    return s;
}

void stack_push(Stack* s, void* item) {
    if (s->top < s->capacity - 1) {
        s->data[++s->top] = item;
    }
}

void* stack_pop(Stack* s) { return (s->top >= 0) ? s->data[s->top--] : NULL; }

void* stack_peek(Stack* s) { return (s->top >= 0) ? s->data[s->top] : NULL; }

int stack_is_empty(Stack* s) { return s->top == -1; }

void stack_free(Stack* s) {
    free(s->data);
    free(s);
}