#include <stdio.h>

#include "bst.h"

int compare(int first, int second);
void print_item(int item);

int main(void) {
    int items[] = {8, 3, 10, 1, 6, 14};
    int items_count = (int)(sizeof(items) / sizeof(items[0]));
    t_btree *root = bstree_create_node(items[0]);
    int i = 1;

    while (i < items_count && root != NULL) {
        bstree_insert(root, items[i], compare);
        i++;
    }

    printf("infix: ");
    bstree_apply_infix(root, print_item);
    printf("\nprefix: ");
    bstree_apply_prefix(root, print_item);
    printf("\npostfix: ");
    bstree_apply_postfix(root, print_item);
    printf("\n");

    bstree_destroy(root);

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

void print_item(int item) { printf("%d ", item); }
