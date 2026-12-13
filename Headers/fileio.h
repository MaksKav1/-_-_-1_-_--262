#ifndef FILEIO_H
#define FILEIO_H
#include <stdio.h>
#include <stdbool.h>
#include "calculations.h"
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
 * @brief Выполняет потоковую обработку измерений.
 * @param in Указатель на входной поток.
 * @param out Указатель на дополнительный выходной поток
 * или NULL.
 * @param dqMax Допустимое изменение Q.
 * @return 1 при завершении обработки, 0 при ошибке
 * или пустом входном потоке.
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
