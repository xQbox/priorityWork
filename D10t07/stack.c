#include "stack.h"

struct stack *init(void) {
    struct stack *created = malloc(sizeof(struct stack));
    if (created != NULL) {
        created->top = NULL;
        created->size = 0;
    }
    return created;
}

int push(struct stack *stack, int value) {
    int result = FAIL;
    if (stack != NULL) {
        struct stack_node *node = malloc(sizeof(struct stack_node));
        if (node != NULL) {
            node->value = value;
            node->next = stack->top;
            stack->top = node;
            stack->size++;
            result = SUCCESS;
        }
    }
    return result;
}

int pop(struct stack *stack, int *value) {
    int result = FAIL;
    if (stack != NULL && value != NULL && stack->top != NULL) {
        struct stack_node *node = stack->top;
        *value = node->value;
        stack->top = node->next;
        stack->size--;
        free(node);
        result = SUCCESS;
    }
    return result;
}

void destroy(struct stack *stack) {
    if (stack != NULL) {
        struct stack_node *current = stack->top;
        while (current != NULL) {
            struct stack_node *next = current->next;
            free(current);
            current = next;
        }
        free(stack);
    }
}
