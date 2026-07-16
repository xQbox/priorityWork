#include "list.h"

struct node *init(struct door door) {
    struct node *root = malloc(sizeof(struct node));
    if (root != NULL) {
        root->door = door;
        root->next = NULL;
    }
    return root;
}

struct node *add_door(struct node *elem, struct door door) {
    struct node *created = NULL;
    if (elem != NULL) {
        created = malloc(sizeof(struct node));
        if (created != NULL) {
            created->door = door;
            created->next = elem->next;
            elem->next = created;
        }
    }
    return created;
}

struct node *find_door(int door_id, struct node *root) {
    struct node *current = root;
    while (current != NULL && current->door.id != door_id) current = current->next;
    return current;
}

struct node *remove_door(struct node *elem, struct node *root) {
    struct node *new_root = root;
    if (elem != NULL && root != NULL) {
        if (elem == root) {
            new_root = root->next;
        } else {
            struct node *prev = root;
            while (prev->next != NULL && prev->next != elem) prev = prev->next;
            if (prev->next == elem) prev->next = elem->next;
        }
        free(elem);
    }
    return new_root;
}

void destroy(struct node *root) {
    struct node *current = root;
    while (current != NULL) {
        struct node *next = current->next;
        free(current);
        current = next;
    }
}
