#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <locale.h>

#define N 100
#define EPS 1e-9

typedef double (*TFun)(double);

typedef struct {
    double x;
    double y;
} Point;

double funY(double x);
double funV(double x);
double funS(double x);
void Out_Rez(TFun f, double xn, double xk, double h);
void plot(double x0, double x1, TFun f);
double golden_max(TFun f, double a, double b);
void save_file(TFun f, double xn, double xk, double h);
void read_file(TFun f, const char* name);
void describe(TFun f, double a, double b);
void make_points(TFun f, double a, double b, double h);
void make_matrix(TFun f, double a, double b, double h);
void get_range(TFun f, double a, double b, double h);

int main() {
    setlocale(LC_ALL, "ru");
    int menu, fnum;
    double a, b, h, x;
    TFun f = NULL;

    while (1) {
        printf("\n--- МЕНЮ ---\n");
        printf("1 - Вычислить значение\n");
        printf("2 - Табулировать\n");
        printf("3 - Записать в файл\n");
        printf("4 - Рассчитать из файла\n");
        printf("5 - Построить график\n");
        printf("6 - Найти максимум (золотое сечение)\n");
        printf("7 - Описать функцию\n");
        printf("8 - Массив точек Point\n");
        printf("9 - Двумерный массив\n");
        printf("10 - Размах по осям\n");
        printf("0 - Выход\n");
        printf("Выбор: ");
        if (scanf("%d", &menu) != 1) { while (getchar() != '\n'); continue; }
        if (menu == 0) break;
        if (menu < 1 || menu > 10) { printf("Ошибка\n"); continue; }

        printf("Функция (1-Y, 2-V, 3-S): ");
        scanf("%d", &fnum);
        if (fnum == 1) f = funY;
        else if (fnum == 2) f = funV;
        else if (fnum == 3) f = funS;
        else { printf("Ошибка\n"); continue; }

        switch (menu) {
        case 1:
            printf("x: "); scanf("%lf", &x);
            printf("y = %lf\n", f(x));
            break;
        case 2:
            printf("a b h: "); scanf("%lf %lf %lf", &a, &b, &h);
            Out_Rez(f, a, b, h);
            break;
        case 3:
            printf("a b h: "); scanf("%lf %lf %lf", &a, &b, &h);
            save_file(f, a, b, h);
            break;
        case 4:
            read_file(f, "dat.txt");
            break;
        case 5:
            printf("x0 x1: "); scanf("%lf %lf", &a, &b);
            plot(a, b, f);
            break;
        case 6:
            printf("a b: "); scanf("%lf %lf", &a, &b);
            printf("max = %lf\n", golden_max(f, a, b));
            break;
        case 7:
            printf("a b: "); scanf("%lf %lf", &a, &b);
            describe(f, a, b);
            break;
        case 8:
            printf("a b h: "); scanf("%lf %lf %lf", &a, &b, &h);
            make_points(f, a, b, h);
            break;
        case 9:
            printf("a b h: "); scanf("%lf %lf %lf", &a, &b, &h);
            make_matrix(f, a, b, h);
            break;
        case 10:
            printf("a b h: "); scanf("%lf %lf %lf", &a, &b, &h);
            get_range(f, a, b, h);
            break;
        }
    }
    return 0;
}

double funY(double x) {
    if (x <= 0) return NAN;
    return log(sqrt(pow(x, 3)));
}

double funV(double x) {
    if (x > 1) {
        double t = tan(x * x - 1);
        return (t >= 0) ? sqrt(t) : NAN;
    }
    if (x >= 0) return -2 * x;
    return exp(cos(x));
}

double funS(double x) {
    if (fabs(x + 1) < EPS) return NAN;
    double t = (x - 1) / (x + 1);
    return t + pow(t, 3) / 3 + pow(t, 5) / 5 + pow(t, 7) / 7;
}

void Out_Rez(TFun f, double xn, double xk, double h) {
    for (double x = xn; x <= xk + EPS; x += h) {
        double y = f(x);
        if (isnan(y)) printf("|x = %5.2lf| y = undefined |\n", x);
        else printf("|x = %5.2lf| y = %8.4lf|\n", x, y);
    }
}

void plot(double x0, double x1, TFun f) {
    int SCREENW = 60, SCREENH = 20;
    char screen[20][60];
    double y[60];
    double hx = (x1 - x0) / (SCREENW - 1);

    for (int i = 0; i < SCREENW; i++) {
        double x = x0 + i * hx;
        y[i] = f(x);
    }
    double ymin = y[0], ymax = y[0];
    for (int i = 1; i < SCREENW; i++) {
        if (isnan(y[i])) continue;
        if (y[i] < ymin) ymin = y[i];
        if (y[i] > ymax) ymax = y[i];
    }
    if (ymax == ymin) ymax += 1;

    for (int i = 0; i < SCREENH; i++)
        for (int j = 0; j < SCREENW; j++) screen[i][j] = ' ';

    for (int i = 0; i < SCREENW; i++) {
        if (isnan(y[i])) continue;
        int j = (int)((ymax - y[i]) / (ymax - ymin) * (SCREENH - 1));
        if (j >= 0 && j < SCREENH) screen[j][i] = '*';
    }

    for (int i = 0; i < SCREENH; i++) {
        for (int j = 0; j < SCREENW; j++) putchar(screen[i][j]);
        putchar('\n');
    }
}

void save_file(TFun f, double xn, double xk, double h) {
    FILE* fp = fopen("dat.txt", "w");
    if (!fp) { printf("Ошибка файла\n"); return; }
    for (double x = xn; x <= xk + EPS; x += h) {
        double y = f(x);
        if (!isnan(y)) fprintf(fp, "%lf,%lf\n", x, y);
    }
    fclose(fp);
    printf("Сохранено в dat.txt\n");
}

void read_file(TFun f, const char* name) {
    FILE* fp = fopen(name, "r");
    if (!fp) { printf("Нет файла\n"); return; }
    double x, y;
    while (fscanf(fp, "%lf,%lf", &x, &y) == 2) {
        printf("x = %lf, y(файл) = %lf, y(функция) = %lf\n", x, y, f(x));
    }
    fclose(fp);
}

double golden_max(TFun f, double a, double b) {
    double phi = (1 + sqrt(5)) / 2;
    double x1 = b - (b - a) / phi, x2 = a + (b - a) / phi;
    for (int i = 0; i < 100; i++) {
        if (f(x1) < f(x2)) { a = x1; x1 = x2; x2 = a + (b - a) / phi; }
        else { b = x2; x2 = x1; x1 = b - (b - a) / phi; }
    }
    return (a + b) / 2;
}

void describe(TFun f, double a, double b) {
    double step = (b - a) / N;
    int inc = 0, dec = 0, zero = 0;
    double prev = f(a);
    for (double x = a + step; x <= b; x += step) {
        double y = f(x);
        if (isnan(y) || isnan(prev)) { prev = y; continue; }
        if (y > prev) inc = 1;
        if (y < prev) dec = 1;
        if (prev * y < 0) zero = 1;
        prev = y;
    }
    printf("Возрастает: %s\n", inc ? "Да" : "Нет");
    printf("Убывает: %s\n", dec ? "Да" : "Нет");
    printf("Монотонна: %s\n", (inc ^ dec) ? "Да" : "Нет");
    printf("Есть корни: %s\n", zero ? "Да" : "Нет");
}

void make_points(TFun f, double a, double b, double h) {
    Point pts[N];
    int n = 0;
    for (double x = a; x <= b + EPS && n < N; x += h) {
        double y = f(x);
        if (isnan(y)) continue;
        pts[n].x = x;
        pts[n].y = y;
        n++;
    }
    printf("Массив точек:\n");
    for (int i = 0; i < n; i++)
        printf("Point[%d] = (%.4lf, %.4lf)\n", i, pts[i].x, pts[i].y);
}

void make_matrix(TFun f, double a, double b, double h) {
    double args[N], vals[N];
    int n = 0;
    for (double x = a; x <= b + EPS && n < N; x += h) {
        double y = f(x);
        if (isnan(y)) continue;
        args[n] = x;
        vals[n] = y;
        n++;
    }
    printf("Двумерный массив (аргумент, значение):\n");
    for (int i = 0; i < n; i++)
        printf("%10.4lf %10.4lf\n", args[i], vals[i]);
}

void get_range(TFun f, double a, double b, double h) {
    double ymin = NAN, ymax = NAN;
    for (double x = a; x <= b + EPS; x += h) {
        double y = f(x);
        if (isnan(y)) continue;
        if (isnan(ymin) || y < ymin) ymin = y;
        if (isnan(ymax) || y > ymax) ymax = y;
    }
    printf("Размах по X: [%lf, %lf]\n", a, b);
    printf("Размах по Y: [%lf, %lf]\n", ymin, ymax);
}