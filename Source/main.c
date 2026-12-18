#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "config.h"
#include "calculations.h"
#include "fileio.h"

void printState(int state)
{
    switch (state)
    {
        case 0:
            printf("Состояние: НОРМА\n");
            break;
        case 1:
            printf("Состояние: ПРЕДУПРЕЖДЕНИЕ\n");
            break;
        case 2:
            printf("Состояние: ТРЕВОГА\n");
            break;
    }
}

int main(void)
{
    double x;
    double q;
    double previousQ = Q0;
    int state;
    int first = 1;

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    
    printf("Мониторинг температуры реактора\n");
    for (int i = 0; i < 2; i++)
    {
        printf("\nИзмерение №%d\n", i + 1);
        printf("Введите температуру X: ");
        if (readTemperature(stdin, &x) != 1)
        {
            printf("Ошибка ввода\n");
            return 1;
        }
        if (x < T_MIN || x > T_MAX)
        {
            printf("Температура вне допустимого диапазона\n");
            return 1;
        }
        q = calculateQ(x);
        state = control(x, q, previousQ, first, DQ_MAX);
        printf("X = %.2f\n", x);
        printf("Q = %.2f\n", q);
        if (!first)
        {
            printf("Изменение Q = %.2f\n",
                   fabs(q - previousQ));
        }
        printState(state);
        previousQ = q;
        first = 0;
    }
    return 0;
}
