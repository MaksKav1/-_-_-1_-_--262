#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "config.h"
#include "calculations.h"
#include "statistics.h"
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
            if (ferror(in))
            {
                return -2;
            }
            return -1;
        }
        if (ferror(in))
        {
            return -2;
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

void processStream(FILE *in, double dqMax)
{
    double x;
    double q;
    double previousQ = Q0;
    double qValues[MAX_MEASUREMENTS];
    int first = 1;
    int state;
    int n = 0;
    int errors = 0;
    int record = 0;
    int result;
    printf("\n===== ОБРАБОТКА ИЗМЕРЕНИЙ =====\n");
    while (1)
    {
        result = readTemperature(in, &x);
        if (result == 0)
        {
            printf("\nДостигнут конец потока\n");
            break;
        }
        if (result == -2)
        {
            fprintf(stderr, "\nОшибка чтения потока\n");
            break;
        }
        record++;
        if (result == -1)
        {
            fprintf(stderr,
                    "Запись №%d: некорректные данные\n",
                    record);
            errors++;
            continue;
        }
        if (x < T_MIN || x > T_MAX)
        {
            fprintf(stderr,
                    "Запись №%d: температура вне диапазона\n",
                    record);
            errors++;
            continue;
        }
        q = calculateQ(x);
        state = control(x, q, previousQ, first, dqMax);
        printf("\nИзмерение №%d\n", record);
        printf("Температура X = %.2f\n", x);
        printf("Показатель Q = %.2f\n", q);
        if (!first)
        {
            printf("Изменение Q = %.2f\n",
                   fabs(q - previousQ));
        }
        switch (state)
        {
            case 0:
                printf("STATE: НОРМА\n");
                break;
            case 1:
                printf("STATE: ПРЕДУПРЕЖДЕНИЕ\n");
                break;
            case 2:
                printf("STATE: ТРЕВОГА\n");
                break;
            default:
                fprintf(stderr, "STATE: НЕИЗВЕСТНО\n");
                break;
        }
        if (n < MAX_MEASUREMENTS)
        {
            qValues[n] = q;
        }
        n++;
        previousQ = q;
        first = 0;
    }
    if (record == 0 && result == 0)
    {
        fprintf(stderr, "Входной поток пуст\n");
        return;
    }
    printf("\n===== РЕЗУЛЬТАТЫ ОБРАБОТКИ =====\n");
    printf("Всего записей: %d\n", record);
    printf("Обработано измерений: %d\n", n);
    printf("Ошибочных записей: %d\n", errors);
    if (n != MAX_MEASUREMENTS)
    {
        fprintf(stderr, "Внимание: требуется 50 показаний\n");
    }
    calculateStatistics(qValues, n);
}

void processFile(const char filename[], double dqMax)
{
    FILE *in;
    if (strcmp(filename, "-") == 0)
    {
        printf("Введите измерения по одному на строку.\n");
        processStream(stdin, dqMax);
        if (feof(stdin))
        {
            clearerr(stdin);
        }
        return;
    }
    in = fopen(filename, "r");
    if (in == NULL)
    {
        fprintf(stderr, "Ошибка открытия файла %s\n", filename);
        return;
    }
    processStream(in, dqMax);
    if (fclose(in) != 0)
    {
        fprintf(stderr, "Ошибка закрытия файла\n");
    }
}