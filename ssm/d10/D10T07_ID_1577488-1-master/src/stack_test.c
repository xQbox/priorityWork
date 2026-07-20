#include "stack.h"

#include <stdio.h>

#define SUCCESS 1
#define FAIL 0

int push_test(void);
int pop_test(void);
void print_test_result(const char *test_name, int result);

int main(void) {
    print_test_result("push_test", push_test());
    print_test_result("pop_test", pop_test());

    return 0;
}

int push_test(void) {
    struct stack *root = init(10);
    struct stack *new_root = NULL;
    int result = FAIL;

    if (root != NULL) {
        new_root = push(root, 20);
    }

    if (new_root != NULL && new_root->data == 20 && new_root->next == root && root->data == 10) {
        result = SUCCESS;
    }

    destroy(new_root == NULL ? root : new_root);

    return result;
}

int pop_test(void) {
    struct stack *bottom = init(10);
    struct stack *root = NULL;
    int result = FAIL;

    if (bottom != NULL) {
        root = push(bottom, 20);
    }

    if (root != NULL) {
        root = pop(root);

        if (root == bottom && root->data == 10) {
            root = pop(root);

            if (root == NULL) {
                result = SUCCESS;
            }
        }
    }

    destroy(root);

    return result;
}

void print_test_result(const char *test_name, int result) {
    printf("%s: %s\n", test_name, result == SUCCESS ? "SUCCESS" : "FAIL");
}
