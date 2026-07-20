#include <stdio.h>
#include <stdlib.h>

#include "print_module.h"

#ifdef DOCUMENTATION_MODULE
#include "documentation_module.h"
#endif

#ifdef DOCUMENTATION_MODULE
void print_documentation_availability(void);
#endif

int main(void) {
    print_log(print_char, Module_load_success_message);

#ifdef DOCUMENTATION_MODULE
    print_documentation_availability();
#endif

    return 0;
}

#ifdef DOCUMENTATION_MODULE
void print_documentation_availability(void) {
    char *documents[Documents_count] = {Documents};
    int *availability_mask = check_available_documentation_module(validate, Documents_count, Documents);

    if (availability_mask != NULL) {
        int i = 0;

        while (i < Documents_count) {
            printf("%d. %-15s : %s\n", i + 1, documents[i],
                   availability_mask[i] ? "available" : "unavailable");
            i++;
        }
    }

    free(availability_mask);
}
#endif
