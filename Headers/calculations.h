#ifndef CALCULATIONS_H
#define CALCULATIONS_H
#include <stdbool.h>
typedef enum
{
    STATE_NORMAL = 0,
    STATE_WARNING = 1,
    STATE_ALARM = 2
} ProcessState;
/**
 * @brief Вычисляет показатель Q по температуре.
 * @param x Температура реактора.
 * @return Рассчитанное значение Q.
 */
double calculateQ(double x);
/**
 * @brief Определяет состояние процесса.
 * @param x Текущая температура.
 * @param q Текущее значение Q.
 * @param previousQ Предыдущее значение Q.
 * @param first Признак первого измерения.
 * @param dqMax Допустимое изменение Q.
 * @return Состояние процесса ProcessState.
 */
ProcessState determineState(double x, double q,
                            double previousQ,
                            bool first, double dqMax);
#endif
