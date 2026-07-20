#include "list.h"

#include <stdio.h>

#define SUCCESS 1
#define FAIL 0

int add_door_test(void);
int remove_door_test(void);
void print_test_result(const char *test_name, int result);

int main(void) {
    print_test_result("add_door_test", add_door_test());
    print_test_result("remove_door_test", remove_door_test());

    return 0;
}

int add_door_test(void) {
    struct door first_door = {1, 0};
    struct door second_door = {2, 1};
    struct node *root = init(first_door);
    struct node *added = add_door(root, second_door);
    int result = FAIL;

    if (root != NULL && added != NULL && root->next == added && added->door.id == second_door.id &&
        added->door.status == second_door.status && added->next == NULL) {
        result = SUCCESS;
    }

    destroy(root);

    return result;
}

int remove_door_test(void) {
    struct door first_door = {1, 0};
    struct door second_door = {2, 0};
    struct door third_door = {3, 1};
    struct node *root = init(first_door);
    struct node *second = add_door(root, second_door);
    struct node *third = add_door(second, third_door);
    int result = FAIL;

    if (root != NULL && second != NULL && third != NULL) {
        root = remove_door(second, root);

        if (root->next == third && find_door(second_door.id, root) == NULL) {
            root = remove_door(root, root);

            if (root == third) {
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
