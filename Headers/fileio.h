#ifndef FILEIO_H
#define FILEIO_H
#include <stdio.h>
#include <stdbool.h>
#include "calculations.h"
#include "statistics.h"
/**
 * @brief Хранит текущее состояние обработки потока.
 */
typedef struct
{
    double previousQ;
    bool first;
    int record;
    int processed;
    int errors;
    Statistics stats;
} StreamContext;
/**
 * @brief Считывает очередное значение температуры.
 * @param in Указатель на входной поток.
 * @param x Указатель для сохранения температуры.
 * @return 1 при успехе, 0 при конце потока,
 * -1 при некорректной записи, -2 при ошибке чтения.
 */
int readTemperature(FILE *in, double *x);
/**
 * @brief Выводит результаты одного измерения.
 * @param out Указатель на выходной поток.
 * @param record Номер записи.
 * @param x Текущая температура.
 * @param q Рассчитанное значение Q.
 * @param previousQ Предыдущее значение Q.
 * @param first Признак первого измерения.
 * @param state Состояние процесса.
 * @return 1 при успешном выводе, 0 при ошибке.
 */
int printMeasurement(FILE *out, int record, double x,
                     double q, double previousQ,
                     bool first, ProcessState state);
/**
 * @brief Выводит итоговую сводку обработки.
 * @param record Общее количество записей.
 * @param processed Количество корректных измерений.
 * @param errors Количество ошибочных записей.
 * @return 1 при успешном выводе, 0 при ошибке.
 */
int printSummary(int record, int processed, int errors);
/**
 * @brief Обрабатывает одну запись входного потока.
 * @param out Дополнительный выходной поток или NULL.
 * @param readResult Результат чтения записи.
 * @param x Значение температуры.
 * @param dqMax Допустимое изменение Q.
 * @param context Указатель на состояние обработки.
 * @return 1 при обработке или пропуске записи,
 * 0 при ошибке вывода.
 */
int processRecord(FILE *out, int readResult, double x,
                  double dqMax, StreamContext *context);
/**
 * @brief Вычисляет и выводит итоговую статистику.
 * @param out Дополнительный выходной поток или NULL.
 * @param stats Накопленные статистические показатели.
 * @return 1 при завершении, 0 при ошибке вывода.
 */
int printFinalStatistics(FILE *out, Statistics stats);
/**
 * @brief Выполняет потоковую обработку измерений.
 * @param in Указатель на входной поток.
 * @param out Дополнительный выходной поток или NULL.
 * @param dqMax Допустимое изменение Q.
 * @return 1 при завершении обработки,
 * 0 при ошибке или пустом входном потоке.
 */
int processStream(FILE *in, FILE *out, double dqMax);
/**
 * @brief Организует обработку файла или stdin.
 * @param filename Имя файла или "-" для stdin.
 * @param dqMax Допустимое изменение Q.
 * @param saveToFile Признак записи результатов в файл.
 * @return 1 при успешной обработке, 0 при ошибке.
 */
int processFile(const char filename[], double dqMax,
                int saveToFile);
#endif
