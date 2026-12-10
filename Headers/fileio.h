#ifndef FILEIO_H
#define FILEIO_H

#include <stdio.h>

/**
 * @brief Считывает очередное значение температуры.
 * @param in Указатель на входной поток.
 * @param x Указатель для сохранения температуры.
 * @return 1 - успешное чтение,
 *         0 - конец файла,
 *        -1 - некорректная запись,
 *        -2 - ошибка чтения.
 */
int readTemperature(FILE *in, double *x);

/**
 * @brief Выполняет обработку измерений из файла.
 * @param filename Имя входного файла.
 * @param dqMax Допустимое изменение Q.
 */
void processFile(const char filename[], double dqMax);

#endif