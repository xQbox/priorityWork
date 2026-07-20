#include <stdio.h>

#include "bst.h"

void run_create_test(int item);

int main(void) {
    run_create_test(21);
    run_create_test(-7);

    return 0;
}

void run_create_test(int item) {
    t_btree *node = bstree_create_node(item);

    printf("input: %d\n", item);

    if (node != NULL) {
        printf("created: %d\n", node->item);
    } else {
        printf("created: FAIL\n");
    }

    bstree_destroy(node);
}
