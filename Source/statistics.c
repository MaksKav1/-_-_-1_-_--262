#include <stdio.h>
#include "config.h"
#include "statistics.h"
Statistics updateStatistics(Statistics stats, double q)
{
    if (stats.count == 0)
    {
        stats.min = q;
        stats.max = q;
    }
    else
    {
        if (q < stats.min)
        {
            stats.min = q;
        }
        if (q > stats.max)
        {
            stats.max = q;
        }
    }
    stats.sum += q;
    stats.count++;
    return stats;
}
Statistics calculateStatistics(Statistics stats)
{
    if (stats.count > 0)
    {
        stats.avg = stats.sum / stats.count;
        stats.range = stats.max - stats.min;
    }
    return stats;
}
int printStatistics(FILE *out, Statistics stats)
{
    return fprintf(out,
                   "\n===== СТАТИСТИЧЕСКИЙ АНАЛИЗ =====\n"
                   "Интервал: Q[%d..%d]\n"
                   "Количество значений: %d\n"
                   "Среднее значение: %.2f\n"
                   "Минимальное значение: %.2f\n"
                   "Максимальное значение: %.2f\n"
                   "Размах: %.2f\n",
                   STAT_START, STAT_END,
                   stats.count, stats.avg,
                   stats.min, stats.max,
                   stats.range) >= 0;
}