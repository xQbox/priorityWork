#include "stack.h"

#include <stdio.h>

static int test_push(void) {
    int result = SUCCESS;
    struct stack *stack = init();
    if (stack == NULL) {
        result = FAIL;
    } else {
        push(stack, 10);
        push(stack, 20);
        if (stack->size != 2 || stack->top->value != 20 || stack->top->next->value != 10) result = FAIL;
    }
    destroy(stack);
    return result;
}

static int test_pop(void) {
    int result = SUCCESS;
    int value = 0;
    struct stack *stack = init();
    if (stack == NULL) {
        result = FAIL;
    } else {
        push(stack, 10);
        push(stack, 20);
        if (pop(stack, &value) != SUCCESS || value != 20 || stack->size != 1)
            result = FAIL;
        else if (pop(stack, &value) != SUCCESS || value != 10 || stack->size != 0)
            result = FAIL;
        else if (pop(stack, &value) != FAIL)
            result = FAIL;
    }
    destroy(stack);
    return result;
}

static void print_result(const char *name, int result) {
    if (result == SUCCESS)
        printf("%s: SUCCESS\n", name);
    else
        printf("%s: FAIL\n", name);
}

int main(void) {
    print_result("тест push", test_push());
    print_result("тест pop", test_pop());
    return 0;
}
