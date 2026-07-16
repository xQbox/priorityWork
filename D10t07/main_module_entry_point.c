#include <stdio.h>

#include "print_module.h"

#ifdef DOCUMENTATION_MODULE
#include <stdlib.h>

#include "documentation_module.h"

static void print_documentation_report(void) {
    int *availability = check_available_documentation_module(validate, DOCUMENTS_COUNT, DOCUMENTS);
    if (availability != NULL) {
        const char *documents[DOCUMENTS_COUNT] = {DOCUMENTS};
        for (int i = 0; i < DOCUMENTS_COUNT; i++) {
            const char *state = "unavailable";
            if (availability[i]) state = "available";
            printf("[%-15s : %s]\n", documents[i], state);
        }
        free(availability);
    }
}
#endif

int main(void) {
    print_log(print_char, MODULE_LOAD_SUCCESS_MESSAGE);
#ifdef DOCUMENTATION_MODULE
    print_documentation_report();
#endif
    return 0;
}
