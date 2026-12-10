#ifndef CALCULATIONS_H
#define CALCULATIONS_H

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
 * @return Код состояния: 0 - норма,
 *         1 - предупреждение, 2 - тревога.
 */
int control(double x, double q, double previousQ,
            int first, double dqMax);

#endif