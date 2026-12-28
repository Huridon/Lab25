#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_N 100
#define MAX_RANGE 100

static int seeded = 0;

void seed_once(void)
{
    if (!seeded)
    {
        int stime;
        long ltime;

        ltime = time(NULL);
        stime = (unsigned)ltime / 2;
        srand(stime);

        seeded = 1;
    }
}

int rand_int_range(int a, int b); 
int rand_int(int mmax);  
double rand_double_range(double dmin, double dmax); 

int* rand_int_array(int n, int mmax);   
int* rand_int_array_range(int n, int a, int b);
double* rand_double_array(int n, double dm); 

int rps_result(int user, int comp);  

int fill_counters(const int* arr, int n, int minv, int maxv, int* counters);

int* shift_from_minmax(int* arr, int n, int type);

int main(void)
{
    setlocale(LC_ALL, "RUS");
    seed_once();

    int m = 1 + rand() % 10;
    int k;

    printf("€ загадала число от 1 до 10. ваш выриант: ");
    do
    {
        if (scanf("%d", &k) != 1)
        {
            printf("ошибка ввода. ¬ведите число: ");
            while (getchar() != '\n');
            continue;
        }

        if (k < m)
        {
            printf("загаданное число больше.попробуйте ещЄ:\n ");
        }

        else if (k > m)
        {
            printf("загаданное число меньше. попробуйте ещЄ:\n ");
        }

        else
        {
            printf("верно! это число %d.\n", m);
        }

    } 
    
    while (k != m);

    printf("\n камень - 1, ножницы - 2, бумага - 3\n");
    int user;
    printf("ваш выбор: ");
    scanf("%d", &user);

    int comp = rand_int(3);
    int r = rps_result(user, comp);

    printf("компьютер выбрал: %d\n", comp);
    if (r == 0)
    {
        printf("ничь€.\n");
    }

    else if (r == 1)
    {
        printf("вы выиграли!\n");
    }

    else
    {
        printf("вы проиграли.\n");
    }

    // задание 2

    int one_int = rand_int(10);
    double one_dbl = rand_double_range(1.0, 5.0);

    printf("rand_int(10) = %d\n", one_int);
    printf("rand_double_range(1.0, 5.0) = %.4lf\n", one_dbl);

    int* int_arr = rand_int_array(5, 10);
    if (int_arr != NULL)
    {
        printf("rand_int_array(5, 10): ");
        for (int i = 0; i < 5; i++)
        {
            printf("%d ", int_arr[i]);
        }

        printf("\n");
        free(int_arr);
    }

    double* dbl_arr = rand_double_array(5, 2.0);
    if (dbl_arr != NULL)
    {
        printf("rand_double_array(5, 2.0): ");
        for (int i = 0; i < 5; i++)
        {
            printf("%.3lf ", dbl_arr[i]);
        }

        printf("\n");
        free(dbl_arr);
    }

    // задание 3

    int N, minv, maxv;

    printf("введите N (1..%d): ", MAX_N);
    if (scanf("%d", &N) != 1 || N < 1 || N > MAX_N)
    {
        printf("N должно быть от 1 до %d.\n", MAX_N);
        return 1;
    }

    printf("введите минимальное значение min: ");
    if (scanf("%d", &minv) != 1)
    {
        printf("ошибка ввода min.\n");
        return 1;
    }

    printf("введите максимальное значение max: ");
    if (scanf("%d", &maxv) != 1)
    {
        printf("ошибка ввода max.\n");
        return 1;
    }

    if (maxv < minv || maxv - minv + 1 > MAX_RANGE)
    {
        printf("ошибка параметров: max должен быть >= min, разброс не более %d.\n", MAX_RANGE);
        return 1;
    }

    int* arr = rand_int_array_range(N, minv, maxv);
    if (arr == NULL)
    {
        printf("ошибка выделени€ пам€ти.\n");
        return 1;
    }

    printf("сгенерированный массив:\n");
    for (int i = 0; i < N; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n\n");

    int counter[MAX_RANGE] = { 0 };
    int max_count = fill_counters(arr, N, minv, maxv, counter);

    printf("uистограмма:\n");
    const int R = 40;
    for (int v = minv; v <= maxv; v++)
    {
        int idx = v - minv;
        int stars = 0;

        if (max_count > 0)
        {
            stars = (int)((double)counter[idx] / max_count * R);
        }

        printf("%4d | ", v);
        for (int s = 0; s < stars; s++)
        {
            putchar('*');
        }

        putchar('\n');
    }

    // дз, вариант 18
    printf("сдвиг влево элементов, начина€ с позиции:\n");
    printf("0 - минимального элемента, 1 Ч максимального.\n");

    int type;
    printf("введите тип: ");
    scanf("%d", &type);

    printf("vассив до сдвига: ");
    for (int i = 0; i < N; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");

    shift_from_minmax(arr, N, type);

    printf("массив после сдвига: ");
    for (int i = 0; i < N; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");

    free(arr);
    return 0;
}

int rand_int_range(int a, int b)
{
    seed_once();

    if (b < a) return a;
    if (b == a) return a;

    return a + rand() % (b - a + 1);
}

int rand_int(int mmax)
{
    seed_once();

    if (mmax <= 0) return 1;
    return 1 + rand() % mmax;
}

double rand_double_range(double dmin, double dmax)
{
    seed_once();

    return dmin + 1.0 * (dmax - dmin) * rand() / RAND_MAX;
}

int* rand_int_array(int n, int mmax)
{
    if (n <= 0) return NULL;

    int* arr = (int*)malloc((size_t)n * sizeof(int));
    if (arr == NULL) return NULL;

    for (int i = 0; i < n; i++)
        arr[i] = rand_int(mmax);

    return arr;
}

int* rand_int_array_range(int n, int a, int b)
{
    if (n <= 0) return NULL;

    int* arr = (int*)malloc((size_t)n * sizeof(int));
    if (arr == NULL) return NULL;

    for (int i = 0; i < n; i++)
        arr[i] = rand_int_range(a, b);

    return arr;
}

double* rand_double_array(int n, double dm)
{
    if (n <= 0) return NULL;

    double* arr = (double*)malloc((size_t)n * sizeof(double));
    if (arr == NULL) return NULL;

    for (int i = 0; i < n; i++)
        arr[i] = rand_double_range(-dm, dm);

    return arr;
}

int rps_result(int user, int comp)
{
    if (user == comp) return 0;

    if ((user == 1 && comp == 2) ||
        (user == 2 && comp == 3) ||
        (user == 3 && comp == 1))
        return 1;

    return 2;
}

int fill_counters(const int* arr, int n, int minv, int maxv, int* counters)
{
    int max_count = 0;

    for (int i = 0; i < n; i++)
    {
        int v = arr[i];
        if (v >= minv && v <= maxv)
        {
            int idx = v - minv;
            counters[idx]++;
            if (counters[idx] > max_count)
                max_count = counters[idx];
        }
    }

    return max_count;
}

int* shift_from_minmax(int* arr, int n, int type)
{
    if (n <= 1) return arr;

    int pos = 0;

    for (int i = 1; i < n; i++)
    {
        if (type == 0)
        {
            if (arr[i] < arr[pos]) pos = i;
        }
        else
        {
            if (arr[i] > arr[pos]) pos = i; 
        }
    }

    int first = arr[pos];
    for (int i = pos; i < n - 1; i++)
    {
        arr[i] = arr[i + 1];
    }

    arr[n - 1] = first;

    return arr;
}