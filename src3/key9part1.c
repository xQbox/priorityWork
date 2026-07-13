/*------------------------------------
	Здравствуй, человек!
	Чтобы получить ключ,
	поработай с комментариями.
-------------------------------------*/

#include <stdio.h>
#define NMAX 10

int getc_int(int *val, int *sep);
int input(int *buffer, int *length);
void output(int *buffer, int length);
int count_even(int *buffer, int length);
int sum_numbers(int *buffer, int length);
int find_numbers(int *buffer, int length, int number, int *numbers);

/*------------------------------------
	Функция получает массив данных
	через stdin.
	Выдает в stdout особую сумму
	и сформированный массив
	специальных элементов
	(выбранных с помощью найденной суммы):
	это и будет частью ключа.
-------------------------------------*/
int main() {
    int buffer[NMAX], numbers[NMAX], length, sum, cnt;
    if (input(buffer, &length) && count_even(buffer, length) > 0) {
        sum = sum_numbers(buffer, length);
        cnt = find_numbers(buffer, length, sum, numbers);
        printf("%d\n", sum);
        output(numbers, cnt);
    } else {
        printf("n/a");
    }
    return 0;
}

/* Читает целое число и символ-разделитель, следующий за ним. */
int getc_int(int *val, int *sep) {
    int c = getchar(), sign = 1, digits = 0, v = 0;
    if (c == '-') {
        sign = -1;
        c = getchar();
    } else if (c == '+') {
        c = getchar();
    }
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = getchar();
        digits++;
    }
    *val = v * sign;
    *sep = c;
    return digits > 0;
}

int input(int *buffer, int *length) {
    int sep, ok, i = 0;
    ok = getc_int(length, &sep) && sep == '\n' && *length >= 1 &&
         *length <= NMAX;
    while (ok && i < *length) {
        ok = getc_int(buffer + i, &sep);
        if (ok) {
            if (i < *length - 1)
                ok = (sep == ' ');
            else
                ok = (sep == '\n' || sep == EOF);
        }
        i++;
    }
    return ok;
}

void output(int *buffer, int length) {
    for (int i = 0; i < length; i++) {
        if (i) printf(" ");
        printf("%d", buffer[i]);
    }
}

/*------------------------------------
	Функция считает количество
	четных элементов (0 — нечетный).
-------------------------------------*/
int count_even(int *buffer, int length) {
    int cnt = 0;
    for (int i = 0; i < length; i++)
        if (buffer[i] % 2 == 0 && buffer[i] != 0) cnt++;
    return cnt;
}

/*------------------------------------
	Функция должна находить
	сумму четных элементов
	с 0-й позиции.
-------------------------------------*/
int sum_numbers(int *buffer, int length) {
    int sum = 0;
    for (int i = 0; i < length; i++)
        if (buffer[i] % 2 == 0 && buffer[i] != 0) sum = sum + buffer[i];
    return sum;
}

/*------------------------------------
	Функция должна находить
	все элементы, на которые нацело
	делится переданное число, и
	записывать их в выходной массив.
-------------------------------------*/
int find_numbers(int *buffer, int length, int number, int *numbers) {
    int cnt = 0;
    for (int i = 0; i < length; i++)
        if (buffer[i] != 0 && number % buffer[i] == 0) {
            numbers[cnt] = buffer[i];
            cnt++;
        }
    return cnt;
}
