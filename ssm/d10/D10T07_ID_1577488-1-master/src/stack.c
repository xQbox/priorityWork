#include "stack.h"

#include <stdlib.h>

struct stack *init(int data) {
    struct stack *root = malloc(sizeof(struct stack));

    if (root != NULL) {
        root->data = data;
        root->next = NULL;
    }

    return root;
}

struct stack *push(struct stack *root, int data) {
    struct stack *new_root = malloc(sizeof(struct stack));

    if (new_root != NULL) {
        new_root->data = data;
        new_root->next = root;
    }

    return new_root;
}

struct stack *pop(struct stack *root) {
    struct stack *new_root = NULL;

    if (root != NULL) {
        new_root = root->next;
        free(root);
    }

    return new_root;
}

void destroy(struct stack *root) {
    while (root != NULL) {
        struct stack *next = root->next;

        free(root);
        root = next;
    }
}
