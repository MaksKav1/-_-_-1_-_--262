#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "fileio.h"

int readTemperature(FILE *in, double *x)
{
    char buffer[256];
    char *end;
    double value;
    int ch;
    if (fgets(buffer, sizeof(buffer), in) == NULL)
    {
        if (ferror(in))
        {
            return -2;
        }
        return 0;
    }
    if (strchr(buffer, '\n') == NULL && !feof(in))
    {
        ch = fgetc(in);
        if (ch != '\n' && ch != EOF)
        {
            while (ch != '\n' && ch != EOF)
            {
                ch = fgetc(in);
            }
            return -1;
        }
    }
    value = strtod(buffer, &end);
    if (end == buffer || !isfinite(value))
    {
        return -1;
    }
    while (isspace((unsigned char)*end))
    {
        end++;
    }
    if (*end != '\0')
    {
        return -1;
    }
    *x = value;
    return 1;
}
