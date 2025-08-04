#ifndef STACK_H
#define STACK_H

typedef struct {
    void** data;
    int top;
    int capacity;
} Stack;

Stack* stack_create(int size);
void stack_push(Stack* s, void* item);
void* stack_pop(Stack* s);
void* stack_peek(Stack* s);
int stack_is_empty(Stack* s);
void stack_free(Stack* s);

#endif