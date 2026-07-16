#include <stdio.h>

#include "bst.h"

static int test_create_node(int item) {
    int result = FAIL;
    t_btree *node = bstree_create_node(item);
    if (node != NULL && node->item == item && node->left == NULL && node->right == NULL) {
        printf("узел item=%d, left=NULL, right=NULL: SUCCESS\n", node->item);
        result = SUCCESS;
    } else {
        printf("узел item=%d: FAIL\n", item);
    }
    free(node);
    return result;
}

int main(void) {
    test_create_node(42);
    test_create_node(-7);
    return 0;
}
