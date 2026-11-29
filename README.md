## Домашнее задание к работе 6 (вар.32)
### Условие задачи
Реализовать функцию calculate (TFun prtf, double *x, int n), которая по заданной указателем prtf функции для значений массива x, размера n вычисляет количество всех значений функции y, для которых выполняются неравенства y > 0,4 или y < - 3.
### 1. Блок-схема

### 2. Реализация программы
```
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

typedef double (*TFun)(double);

void calculate(TFun prtf, double *x, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        double y = prtf(x[i]);
        if (y > 0.4 || y < -3) {
            count++;
        }
    }
    printf("4. Количество значений (y > 0.4 или y < -3): %d\n", count);
}

double funV(double x) {
    if (x > 1) {
        double t = tan(x * x - 1);
        return (t >= 0) ? sqrt(t) : NAN;
    }
    if (x >= 0) return -2 * x;
    return exp(cos(x));
}

int main() {
    setlocale(LC_ALL, "Russian");
    double x[] = {0.5, 1.5, 2.5, 3.5, 4.5};
    int n = sizeof(x) / sizeof(x[0]);
    calculate(funV, x, n);
    return 0;
}
```

### 3. Результат работы программы
```
Введите три стороны треугольника A, B, C: 15 55 44
разносторонний треугольник
```
### 4. Информация о разработчике
Федорова Евгения бИД-261
