#include "documentation_module.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

int validate(char *data) { return !strcmp(data, AVAILABLE_DOCUMENT); }

int *check_available_documentation_module(int (*validate)(char *), int document_count, ...) {
    int *mask = NULL;
    if (validate != NULL && document_count > 0) {
        mask = malloc(sizeof(int) * document_count);
        if (mask != NULL) {
            va_list documents;
            va_start(documents, document_count);
            for (int i = 0; i < document_count; i++) {
                char *document = va_arg(documents, char *);
                mask[i] = validate(document);
            }
            va_end(documents);
        }
    }
    return mask;
}
