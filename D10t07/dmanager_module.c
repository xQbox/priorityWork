#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "door_struct.h"

#define DOORS_COUNT 15
#define MAX_ID_SEED 10000

void initialize_doors(struct door *doors) {
    srand(time(0));

    int seed = rand() % MAX_ID_SEED;
    for (int i = 0; i < DOORS_COUNT; i++) {
        doors[i].id = (i + seed) % DOORS_COUNT;
        doors[i].status = rand() % 2;
    }
}

static struct door *build_list(struct door *doors) {
    for (int i = 0; i < DOORS_COUNT - 1; i++) doors[i].next = &doors[i + 1];
    doors[DOORS_COUNT - 1].next = NULL;
    return &doors[0];
}

static struct door *insert_sorted(struct door *sorted, struct door *node) {
    struct door *result = sorted;
    if (sorted == NULL || node->id < sorted->id) {
        node->next = sorted;
        result = node;
    } else {
        struct door *current = sorted;
        while (current->next != NULL && current->next->id < node->id) current = current->next;
        node->next = current->next;
        current->next = node;
    }
    return result;
}

static struct door *sort_list(struct door *head) {
    struct door *sorted = NULL;
    while (head != NULL) {
        struct door *node = head;
        head = head->next;
        sorted = insert_sorted(sorted, node);
    }
    return sorted;
}

static void close_all_doors(struct door *head) {
    for (struct door *current = head; current != NULL; current = current->next) current->status = 0;
}

static void print_doors(const struct door *head) {
    for (const struct door *current = head; current != NULL; current = current->next)
        printf("%d, %d\n", current->id, current->status);
}

int main(void) {
    struct door doors[DOORS_COUNT];
    initialize_doors(doors);
    struct door *head = build_list(doors);
    close_all_doors(head);
    head = sort_list(head);
    print_doors(head);
    return 0;
}
