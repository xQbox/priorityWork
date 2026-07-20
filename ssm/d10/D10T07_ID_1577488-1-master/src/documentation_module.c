#include "documentation_module.h"

#include <stdarg.h>
#include <stdlib.h>

int *check_available_documentation_module(int (*validate)(char *), int document_count, ...) {
    int *availability_mask = NULL;

    if (validate != NULL && document_count > 0) {
        availability_mask = malloc((size_t)document_count * sizeof(int));
    }

    if (availability_mask != NULL) {
        va_list arguments;
        int i = 0;

        va_start(arguments, document_count);

        while (i < document_count) {
            char *document = va_arg(arguments, char *);

            availability_mask[i] = validate(document);
            i++;
        }

        va_end(arguments);
    }

    return availability_mask;
}

int validate(char *data) {
    int validation_result = !strcmp(data, Available_document);

    return validation_result;
}
