#ifndef FILEIO_H
#define FILEIO_H
#include <stdio.h>
#include "calculations.h"
/**
 * @brief Считывает очередное значение температуры.
 * @param in Входной поток.
 * @param x Указатель для сохранения температуры.
 * @return 1 - успех, 0 - конец потока,
 *        -1 - некорректные данные, -2 - ошибка чтения.
 */
int readTemperature(FILE *in, double *x);
/**
 * @brief Выводит результаты одного измерения.
 * @param out Выходной поток.
 * @param record Номер записи.
 * @param x Температура.
 * @param q Значение Q.
 * @param previousQ Предыдущее значение Q.
 * @param first Признак первого измерения.
 * @param state Состояние процесса.
 * @return 1 - успех, 0 - ошибка вывода.
 */
int printMeasurement(FILE *out, int record, double x,
                     double q, double previousQ,
                     int first, ProcessState state);
/**
 * @brief Обрабатывает измерения из входного потока.
 * @param in Входной поток.
 * @param out Дополнительный выходной поток или NULL.
 * @param dqMax Допустимое изменение Q.
 */
void processStream(FILE *in, FILE *out, double dqMax);
/**
 * @brief Открывает потоки и запускает обработку.
 * @param filename Имя файла или "-" для stdin.
 * @param dqMax Допустимое изменение Q.
 * @param saveToFile Признак записи результатов в файл.
 */
void processFile(const char filename[], double dqMax,
                 int saveToFile);
#endif