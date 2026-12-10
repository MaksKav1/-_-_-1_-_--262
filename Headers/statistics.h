#ifndef STATISTICS_H
#define STATISTICS_H
#include <stdio.h>
typedef struct
{
    double sum;
    double avg;
    double min;
    double max;
    double range;
    int count;
} Statistics;
/**
 * @brief Добавляет очередное значение Q в статистику.
 * @param stats Текущая статистика.
 * @param q Добавляемое значение.
 * @return Обновлённая статистика.
 */
Statistics updateStatistics(Statistics stats, double q);
/**
 * @brief Вычисляет итоговые статистические показатели.
 * @param stats Накопленная статистика.
 * @return Структура с результатами вычислений.
 */
Statistics calculateStatistics(Statistics stats);
/**
 * @brief Выводит статистические показатели.
 * @param out Выходной поток.
 * @param stats Рассчитанная статистика.
 * @return 1 - успех, 0 - ошибка вывода.
 */
int printStatistics(FILE *out, Statistics stats);
#endif