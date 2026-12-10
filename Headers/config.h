#ifndef CONFIG_H
#define CONFIG_H

// Границы допустимых значений температуры
#define T_MIN 60.0
#define T_MAX 100.0

// Границы нормального диапазона
#define T_LOW 72.0
#define T_HIGH 88.0
#define T_CENTER 80.0

// Базовое значение Q и порог изменения
#define Q0 45.0
#define DQ_MAX 7.0

// Коэффициенты расчётных формул
#define Q_LOW_OFFSET 10.0
#define Q_HIGH_OFFSET 55.0
#define LOW_FACTOR 2.0
#define HIGH_FACTOR 3.0
#define DIVISOR 3.0
#define SQRT_OFFSET 1.0

// Количество измерений и интервал статистики
#define MAX_MEASUREMENTS 50
#define STAT_START 6
#define STAT_END 17

#endif