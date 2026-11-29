#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

typedef double (*TFun)(double);

void calculate(TFun prtf, double* x, int n) {
    if (n <= 0) return;

    double y = prtf(x[0]);
    double ymin = y, ymax = y;
    double product = 1.0;
    int count = 0, has_prod = 0;

    for (int i = 0; i < n; i++) {
        y = prtf(x[i]);

        if (y < ymin) ymin = y;
        if (y > ymax) ymax = y;

        if (y > 0 && y < 3.2) {
            product *= y;
            has_prod = 1;
        }

        if (y > 0.4 || y < -3) {
            count++;
        }
    }

    printf("2. Сумма max и min: %lf + %lf = %lf\n", ymax, ymin, ymax + ymin);
    if (has_prod) printf("3. Произведение (0 < y < 3.2): %lf\n", product);
    else printf("3. Произведение (0 < y < 3.2): нет значений\n");
    printf("4. Количество (y > 0.4 или y < -3): %d\n", count);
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
    setlocale(LC_ALL, "rus");
    double x[] = { 0.5, 1.5, 2.5, 3.5, 4.5 };
    int n = sizeof(x) / sizeof(x[0]);
    calculate(funV, x, n);
    return 0;
}