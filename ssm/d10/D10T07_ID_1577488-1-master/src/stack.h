#ifndef STACK_H
#define STACK_H

struct stack {
    int data;
    struct stack *next;
};

struct stack *init(int data);
struct stack *push(struct stack *root, int data);
struct stack *pop(struct stack *root);
void destroy(struct stack *root);

#endif
