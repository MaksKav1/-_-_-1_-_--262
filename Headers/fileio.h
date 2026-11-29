#ifndef FILEIO_H
#define FILEIO_H

#include <stdio.h>

int readTemperature(FILE *in, double *x);
void processFile(const char filename[], double dqMax);

#endif
