#ifndef FILEIO_H
#define FILEIO_H

#include <stdio.h>

/**
 * @brief Считывает очередное значение температуры.
 * @param in Входной поток.
 * @param x Указатель для сохранения температуры.
 * @return 1 - успех, 0 - конец потока,
 *        -1 - некорректные данные, -2 - ошибка чтения.
 */
int readTemperature(FILE *in, double *x);

/**
 * @brief Обрабатывает измерения из входного потока.
 * @param in Входной поток.
 * @param dqMax Допустимое изменение Q.
 */
void processStream(FILE *in, double dqMax);

/**
 * @brief Выбирает и открывает источник измерений.
 * @param filename Имя файла или "-" для stdin.
 * @param dqMax Допустимое изменение Q.
 */
void processFile(const char filename[], double dqMax);

#endif