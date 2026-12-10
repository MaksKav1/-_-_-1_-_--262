#ifndef CALCULATIONS_H
#define CALCULATIONS_H
typedef enum
{
    STATE_NORMAL = 0,
    STATE_WARNING = 1,
    STATE_ALARM = 2
} ProcessState;
/**
 * @brief Вычисляет показатель Q по температуре X.
 * @param x Значение температуры.
 * @return Рассчитанное значение Q.
 */
double calculateQ(double x);
/**
 * @brief Определяет состояние процесса.
 * @param x Текущее значение температуры.
 * @param q Текущее значение Q.
 * @param previousQ Предыдущее значение Q.
 * @param first Признак первого измерения.
 * @param dqMax Допустимое изменение Q.
 * @return Состояние процесса.
 */
ProcessState determineState(double x, double q,
                            double previousQ,
                            int first, double dqMax);
#endif