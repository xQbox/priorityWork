#ifndef DATA_IO_H
#define DATA_IO_H

#define SUCCESS 0
#define ERROR 1

int read_size(int *n);
int create_data(double **data, int n);
int free_data(void *p);
void input(double *data, int n);
void output(double *data, int n);

#endif
