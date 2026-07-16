#include "list.h"

#include <stdio.h>

static int test_add_door(void) {
    int result = SUCCESS;
    struct door first = {1, 0};
    struct door second = {2, 1};
    struct node *root = init(first);
    const struct node *added = add_door(root, second);
    if (root == NULL || added == NULL)
        result = FAIL;
    else if (root->next != added || added->door.id != 2 || added->door.status != 1)
        result = FAIL;
    else if (added->next != NULL)
        result = FAIL;
    destroy(root);
    return result;
}

static int test_remove_door(void) {
    int result = SUCCESS;
    struct door first = {1, 0};
    struct door second = {2, 0};
    struct door third = {3, 0};
    struct node *root = init(first);
    struct node *middle = add_door(root, second);
    const struct node *last = add_door(middle, third);
    root = remove_door(middle, root);
    if (root == NULL || root->next != last)
        result = FAIL;
    else if (root->door.id != 1 || last->door.id != 3 || last->next != NULL)
        result = FAIL;
    destroy(root);
    return result;
}

static int test_find_door(void) {
    int result = SUCCESS;
    struct door first = {1, 0};
    struct door second = {2, 0};
    struct node *root = init(first);
    const struct node *added = add_door(root, second);
    if (find_door(2, root) != added || find_door(1, root) != root)
        result = FAIL;
    else if (find_door(42, root) != NULL)
        result = FAIL;
    destroy(root);
    return result;
}

static void print_result(const char *name, int result) {
    if (result == SUCCESS)
        printf("%s: SUCCESS\n", name);
    else
        printf("%s: FAIL\n", name);
}

int main(void) {
    print_result("тест add_door", test_add_door());
    print_result("тест remove_door", test_remove_door());
    print_result("тест find_door", test_find_door());
    return 0;
}
