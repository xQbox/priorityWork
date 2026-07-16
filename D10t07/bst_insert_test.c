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

static void report_insertion(t_btree *root, int item, int (*cmpf)(int, int)) {
    t_btree *current = root;
    int placed = 0;
    while (placed == 0) {
        t_btree *next = current->right;
        const char *side = "правым";
        if (cmpf(item, current->item) < 0) {
            next = current->left;
            side = "левым";
        }
        if (next == NULL) {
            printf("  %d -> %s потомком узла %d\n", item, side, current->item);
            placed = 1;
        } else {
            current = next;
        }
    }
}

static void build_and_show(const int *values, int count) {
    t_btree *root = bstree_create_node(values[0]);
    if (root != NULL) {
        printf("  %d -> корень\n", values[0]);
        for (int i = 1; i < count; i++) {
            report_insertion(root, values[i], cmp_int);
            bstree_insert(root, values[i], cmp_int);
        }
        free_tree(root);
    }
}

int main(void) {
    const int first[] = {8, 3, 10, 1, 6, 14, 4, 7, 13};
    const int second[] = {50, 30, 70, 20, 40, 60, 80};
    printf("Набор 1:\n");
    build_and_show(first, 9);
    printf("Набор 2:\n");
    build_and_show(second, 7);
    return 0;
}
