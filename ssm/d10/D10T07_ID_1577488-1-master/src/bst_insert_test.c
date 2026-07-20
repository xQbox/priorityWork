#include <stdio.h>

#include "bst.h"

int compare(int first, int second);
void run_insert_test(int root_item, int left_item, int right_item);

int main(void) {
    run_insert_test(10, 5, 15);
    run_insert_test(0, -10, 10);

    return 0;
}

int compare(int first, int second) {
    int result = 0;

    if (first < second) {
        result = -1;
    } else if (first > second) {
        result = 1;
    }

    return result;
}

void run_insert_test(int root_item, int left_item, int right_item) {
    t_btree *root = bstree_create_node(root_item);

    if (root != NULL) {
        bstree_insert(root, left_item, compare);
        bstree_insert(root, right_item, compare);
    }

    printf("root: %d, left: %d, right: %d\n", root_item, left_item, right_item);

    if (root != NULL && root->left != NULL && root->right != NULL) {
        printf("inserted: %d <- %d -> %d\n", root->left->item, root->item, root->right->item);
    } else {
        printf("inserted: FAIL\n");
    }

    bstree_destroy(root);
}
