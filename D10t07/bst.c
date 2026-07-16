#include "bst.h"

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
    if (root != NULL && cmpf != NULL) {
        t_btree *current = root;
        int done = 0;
        while (done == 0) {
            t_btree **next = &current->right;
            if (cmpf(item, current->item) < 0) next = &current->left;
            if (*next == NULL) {
                *next = bstree_create_node(item);
                done = 1;
            } else {
                current = *next;
            }
        }
    }
}

void bstree_apply_infix(t_btree *root, void (*applyf)(int)) {
    if (root != NULL && applyf != NULL) {
        bstree_apply_infix(root->left, applyf);
        applyf(root->item);
        bstree_apply_infix(root->right, applyf);
    }
}

void bstree_apply_prefix(t_btree *root, void (*applyf)(int)) {
    if (root != NULL && applyf != NULL) {
        applyf(root->item);
        bstree_apply_prefix(root->left, applyf);
        bstree_apply_prefix(root->right, applyf);
    }
}

void bstree_apply_postfix(t_btree *root, void (*applyf)(int)) {
    if (root != NULL && applyf != NULL) {
        bstree_apply_postfix(root->left, applyf);
        bstree_apply_postfix(root->right, applyf);
        applyf(root->item);
    }
}
