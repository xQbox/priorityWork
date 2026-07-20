#include "list.h"

#include <stdlib.h>

struct node *init(struct door door) {
    struct node *root = malloc(sizeof(struct node));

    if (root != NULL) {
        root->door = door;
        root->next = NULL;
    }

    return root;
}

struct node *add_door(struct node *elem, struct door door) {
    struct node *new_node = NULL;

    if (elem != NULL) {
        new_node = malloc(sizeof(struct node));
    }

    if (new_node != NULL) {
        new_node->door = door;
        new_node->next = elem->next;
        elem->next = new_node;
    }

    return new_node;
}

struct node *find_door(int door_id, struct node *root) {
    struct node *result = NULL;
    struct node *current = root;

    while (current != NULL && result == NULL) {
        if (current->door.id == door_id) {
            result = current;
        }

        current = current->next;
    }

    return result;
}

struct node *remove_door(struct node *elem, struct node *root) {
    struct node *previous = NULL;

    if (elem != NULL && root == elem) {
        root = root->next;
        free(elem);
    } else if (elem != NULL) {
        previous = root;

        while (previous != NULL && previous->next != elem) {
            previous = previous->next;
        }

        if (previous != NULL) {
            previous->next = elem->next;
            free(elem);
        }
    }

    return root;
}

void destroy(struct node *root) {
    while (root != NULL) {
        struct node *next = root->next;

        free(root);
        root = next;
    }
}
