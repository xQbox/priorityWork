#include <stdio.h>

#include "bst.h"

static int cmp_int(int a, int b) {
    int result = 0;
    if (a < b)
        result = -1;
    else if (a > b)
        result = 1;
    return result;
}

static void free_tree(t_btree *root) {
    if (root != NULL) {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}

static void print_item(int item) { printf("%d ", item); }

static t_btree *build_tree(const int *values, int count) {
    t_btree *root = bstree_create_node(values[0]);
    if (root != NULL) {
        for (int i = 1; i < count; i++) bstree_insert(root, values[i], cmp_int);
    }
    return root;
}

static void show_traversals(const int *values, int count) {
    t_btree *root = build_tree(values, count);
    if (root != NULL) {
        printf("infix:   ");
        bstree_apply_infix(root, print_item);
        printf("\nprefix:  ");
        bstree_apply_prefix(root, print_item);
        printf("\npostfix: ");
        bstree_apply_postfix(root, print_item);
        printf("\n");
        free_tree(root);
    }
}

int main(void) {
    const int first[] = {8, 3, 10, 1, 6, 14, 4, 7, 13};
    const int second[] = {50, 30, 70, 20, 40, 60, 80};
    printf("Набор 1:\n");
    show_traversals(first, 9);
    printf("Набор 2:\n");
    show_traversals(second, 7);
    return 0;
}
