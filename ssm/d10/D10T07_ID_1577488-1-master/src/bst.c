#include "bst.h"

#include <stdlib.h>

t_btree *bstree_create_node(int item) {
    t_btree *node = malloc(sizeof(t_btree));

    if (node != NULL) {
        node->left = NULL;
        node->right = NULL;
        node->item = item;
    }

    return node;
}

void bstree_insert(t_btree *root, int item, int (*cmpf)(int, int)) {
    t_btree *current = root;
    int is_finished = 0;

    while (current != NULL && !is_finished) {
        t_btree **next = cmpf(item, current->item) < 0 ? &current->left : &current->right;

        if (*next == NULL) {
            *next = bstree_create_node(item);
            is_finished = 1;
        } else {
            current = *next;
        }
    }
}

void bstree_apply_infix(t_btree *root, void (*applyf)(int)) {
    if (root != NULL) {
        bstree_apply_infix(root->left, applyf);
        applyf(root->item);
        bstree_apply_infix(root->right, applyf);
    }
}

void bstree_apply_prefix(t_btree *root, void (*applyf)(int)) {
    if (root != NULL) {
        applyf(root->item);
        bstree_apply_prefix(root->left, applyf);
        bstree_apply_prefix(root->right, applyf);
    }
}

void bstree_apply_postfix(t_btree *root, void (*applyf)(int)) {
    if (root != NULL) {
        bstree_apply_postfix(root->left, applyf);
        bstree_apply_postfix(root->right, applyf);
        applyf(root->item);
    }
}

void bstree_destroy(t_btree *root) {
    if (root != NULL) {
        bstree_destroy(root->left);
        bstree_destroy(root->right);
        free(root);
    }
}
