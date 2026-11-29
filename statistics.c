#include <stdio.h>
#include "config.h"
#include "statistics.h"

void calculateStatistics(const double q[], int n)
{
    double sum = 0.0;
    double average;
    double minimum;
    double maximum;
    double range;
    int count = 0;
    int i;

    if (n <= STAT_END)
    {
        printf("\nНедостаточно данных для статистики\n");
        printf("Необходимо минимум %d показаний\n",
               STAT_END + 1);
        return;
    }
    minimum = q[STAT_START];
    maximum = q[STAT_START];
    for (i = STAT_START; i <= STAT_END; i++)
    {
        sum += q[i];
        count++;

        if (q[i] < minimum)
        {
            minimum = q[i];
        }

        if (q[i] > maximum)
        {
            maximum = q[i];
        }
    }
    average = sum / count;
    range = maximum - minimum;
    printf("\n===== СТАТИСТИЧЕСКИЙ АНАЛИЗ =====\n");
    printf("Интервал: Q[%d..%d]\n", STAT_START, STAT_END);
    printf("Количество значений: %d\n", count);
    printf("Среднее значение: %.2f\n", average);
    printf("Минимальное значение: %.2f\n", minimum);
    printf("Максимальное значение: %.2f\n", maximum);
    printf("Размах: %.2f\n", range);
}
