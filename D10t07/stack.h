#ifndef STACK_H
#define STACK_H

#include <stdlib.h>

#define SUCCESS 1
#define FAIL 0

struct stack_node {
    int value;
    struct stack_node *next;
};

struct stack {
    struct stack_node *top;
    int size;
};

struct stack *init(void);
int push(struct stack *stack, int value);
int pop(struct stack *stack, int *value);
void destroy(struct stack *stack);

#endif
