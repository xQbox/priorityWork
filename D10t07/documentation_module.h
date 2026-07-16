#ifndef DOCUMENTATION_MODULE_H
#define DOCUMENTATION_MODULE_H

#define DOCUMENTS "Linked lists", "Queues", "Maps", "Binary Trees"
#define AVAILABLE_DOCUMENT "Binary Trees"
#define DOCUMENTS_COUNT 4

int *check_available_documentation_module(int (*validate)(char *), int document_count, ...);
int validate(char *data);

#endif
