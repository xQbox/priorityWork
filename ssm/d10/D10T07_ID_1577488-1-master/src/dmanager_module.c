#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "door_struct.h"

#define DOORS_COUNT 15
#define MAX_ID_SEED 10000

void initialize_doors(struct door *doors);
void sort_doors(struct door *doors, int doors_count);
void close_doors(struct door *doors, int doors_count);
void print_doors(const struct door *doors, int doors_count);

int main(void) {
    struct door doors[DOORS_COUNT];

    initialize_doors(doors);
    sort_doors(doors, DOORS_COUNT);
    close_doors(doors, DOORS_COUNT);
    print_doors(doors, DOORS_COUNT);

    return 0;
}

void sort_doors(struct door *doors, int doors_count) {
    int i = 0;

    while (i < doors_count - 1) {
        int j = 0;

        while (j < doors_count - i - 1) {
            if (doors[j].id > doors[j + 1].id) {
                struct door temporary = doors[j];

                doors[j] = doors[j + 1];
                doors[j + 1] = temporary;
            }

            j++;
        }

        i++;
    }
}

void close_doors(struct door *doors, int doors_count) {
    int i = 0;

    while (i < doors_count) {
        doors[i].status = 0;
        i++;
    }
}

void print_doors(const struct door *doors, int doors_count) {
    int i = 0;

    while (i < doors_count) {
        printf("%d, %d\n", doors[i].id, doors[i].status);
        i++;
    }
}

// Doors initialization function
// ATTENTION!!!
// DO NOT CHANGE!
void initialize_doors(struct door *doors) {
    srand(time(0));

    int seed = rand() % MAX_ID_SEED;
    for (int i = 0; i < DOORS_COUNT; i++) {
        doors[i].id = (i + seed) % DOORS_COUNT;
        doors[i].status = rand() % 2;
    }
}
