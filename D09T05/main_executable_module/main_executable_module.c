#include <stdio.h>

#include "../data_libs/data_io.h"
#include "../yet_another_decision_module/decision.h"

#ifdef DYNAMIC_LIB
#include <dlfcn.h>
#define DATA_PROCESS_LIB "data_process.so"
#else
#include "../data_module/data_process.h"
#endif

typedef struct {
    void *handle;
    int (*normalization)(double *data, int n);
    void (*sort)(double *data, int n);
} process_api;

int load_process_api(process_api *api);
int unload_process_api(process_api *api);
int run_analysis(process_api *api, double *data, int n);

int main() {
    process_api api = {NULL, NULL, NULL};
    double *data = NULL;
    int n = 0;
    int rc = load_process_api(&api);
    if (rc == SUCCESS) {
        printf("LOAD DATA...\n");
        rc = read_size(&n);
    }
    if (rc == SUCCESS) {
        rc = create_data(&data, n);
    }
    if (rc == SUCCESS) {
        input(data, n);
        rc = run_analysis(&api, data, n);
    }
    if (rc != SUCCESS) {
        printf("ERROR");
    }
    free_data(data);
    unload_process_api(&api);
    return rc;
}

int load_process_api(process_api *api) {
    int rc = SUCCESS;
#ifdef DYNAMIC_LIB
    api->handle = dlopen(DATA_PROCESS_LIB, RTLD_LAZY);
    if (api->handle == NULL) {
        rc = ERROR;
    }
    if (rc == SUCCESS) {
        api->normalization = (int (*)(double *, int))dlsym(api->handle, "normalization");
        api->sort = (void (*)(double *, int))dlsym(api->handle, "sort");
        if (api->normalization == NULL || api->sort == NULL) {
            rc = ERROR;
        }
    }
#else
    api->normalization = normalization;
    api->sort = sort;
#endif
    return rc;
}

int unload_process_api(process_api *api) {
    int rc = SUCCESS;
    if (api->handle == NULL) {
        rc = ERROR;
    }
#ifdef DYNAMIC_LIB
    if (rc == SUCCESS) {
        dlclose(api->handle);
    }
#endif
    return rc;
}

int run_analysis(process_api *api, double *data, int n) {
    int rc = SUCCESS;

    printf("RAW DATA:\n\t");
    output(data, n);

    printf("\nNORMALIZED DATA:\n\t");
    if (api->normalization(data, n)) {
        output(data, n);

        printf("\nSORTED NORMALIZED DATA:\n\t");
        api->sort(data, n);
        output(data, n);

        printf("\nFINAL DECISION:\n\t");
        printf("%s", make_decision(data, n) ? "YES" : "NO");
    } else {
        rc = ERROR;
    }

    return rc;
}
