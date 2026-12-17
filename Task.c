#include <stdio.h>
#include <windows.h>

#define MAX 10

int find_left(double row[], int n, double X, int* steps)
{
    int l = 0;
    int r = n - 1;
    *steps = 0;

    while (l < r)
    {
        int mid = (l + r) / 2;
        (*steps)++;
        // при рівності не виходимо, а тягнемо праву межу на mid
        if (row[mid] < X)
            l = mid + 1;
        else
            r = mid;
    }
    // l == r, лишилось глянути один елемент
    (*steps)++;
    if (row[l] == X)
        return l;
    return -1;
}

int linear_steps(double row[], int n, double X)
{
    int j = 0;
    while (j < n && row[j] != X)
        j++;
    if (j < n)
        return j + 1;
    return n;
}

void wait_enter(void)
{
    int c;
    // спочатку доїдаємо залишок рядка після scanf, потім чекаємо Enter
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
    getchar();
}

int main(void)
{
    double A[MAX][MAX];
    double X;
    int m, n;
    int found = 0;

    SetConsoleOutputCP(CP_UTF8);

    printf("Введи m і n (за умовою від 7 до 10): ");
    if (scanf("%d %d", &m, &n) != 2 || m < 1 || m > MAX || n < 1 || n > MAX)
    {
        printf("Розміри мають бути від 1 до %d\n", MAX);
        wait_enter();
        return 1;
    }

    printf("Введи X: ");
    scanf("%lf", &X);

    printf("Тепер матрицю, кожен рядок за незменшенням:\n");
    for (int i = 0; i < m; i++)
    {
        printf("Рядок %d (елементів: %d): ", i + 1, n);
        for (int j = 0; j < n; j++)
            scanf("%lf", &A[i][j]);
    }

    printf("\nМатриця:\n");
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
            printf("%8g", A[i][j]);
        printf("\n");
    }

    printf("\nШукаємо X = %g\n", X);
    for (int i = 0; i < m; i++)
    {
        int steps;
        int j = find_left(A[i], n, X, &steps);
        int lin = linear_steps(A[i], n, X);

        if (j != -1)
        {
            printf("Рядок %d: є, координати (%d, %d)", i + 1, i + 1, j + 1);
            found = 1;
        }
        else
            printf("Рядок %d: немає", i + 1);
        printf(" | порівнянь: двійковий %d, лінійний %d\n", steps, lin);
    }

    if (!found)
        printf("\nX немає в жодному рядку\n");

    wait_enter();
    return 0;
}
