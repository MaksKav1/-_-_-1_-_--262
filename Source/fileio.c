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
int printMeasurement(FILE *out, int record, double x,
                     double q, double previousQ,
                     int first, ProcessState state)
{
    const char *stateName;
    switch (state)
    {
        case STATE_NORMAL:
            stateName = "НОРМА";
            break;
        case STATE_WARNING:
            stateName = "ПРЕДУПРЕЖДЕНИЕ";
            break;
        case STATE_ALARM:
            stateName = "ТРЕВОГА";
            break;
        default:
            return 0;
    }
    if (fprintf(out, "\nИзмерение №%d\n", record) < 0)
    {
        return 0;
    }
    if (fprintf(out, "Температура X = %.2f\n", x) < 0)
    {
        return 0;
    }
    if (fprintf(out, "Показатель Q = %.2f\n", q) < 0)
    {
        return 0;
    }
    if (!first)
    {
        if (fprintf(out, "Изменение Q = %.2f\n",
                    fabs(q - previousQ)) < 0)
        {
            return 0;
        }
    }
    if (fprintf(out, "STATE: %s\n", stateName) < 0)
    {
        return 0;
    }
    return 1;
}
void processStream(FILE *in, FILE *out, double dqMax)
{
    double x;
    double q;
    double previousQ = Q0;
    double qValues[MAX_MEASUREMENTS];
    int first = 1;
    ProcessState state;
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
            fprintf(stderr, "Ошибка чтения потока\n");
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
        state = determineState(x, q, previousQ, first, dqMax);
        if (!printMeasurement(stdout, record, x, q,
                              previousQ, first, state))
        {
            fprintf(stderr, "Ошибка вывода результатов\n");
            break;
        }
        if (out != NULL)
        {
            if (!printMeasurement(out, record, x, q,
                                  previousQ, first, state))
            {
                fprintf(stderr, "Ошибка записи результатов\n");
                break;
            }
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
void processFile(const char filename[], double dqMax,
                 int saveToFile)
{
    FILE *in;
    FILE *out = NULL;
    if (saveToFile &&
        (strcmp(filename, "output.txt") == 0 ||
         strcmp(filename, "./output.txt") == 0))
    {
        fprintf(stderr, "Входной и выходной файлы совпадают\n");
        return;
    }
    if (strcmp(filename, "-") == 0)
    {
        in = stdin;
        printf("Введите измерения по одному на строку.\n");
    }
    else
    {
        in = fopen(filename, "r");
        if (in == NULL)
        {
            fprintf(stderr, "Ошибка открытия файла %s\n",
                    filename);
            return;
        }
    }
    if (saveToFile)
    {
        out = fopen("output.txt", "w");
        if (out == NULL)
        {
            fprintf(stderr, "Ошибка открытия output.txt\n");
            if (in != stdin)
            {
                fclose(in);
            }
            return;
        }
    }
    processStream(in, out, dqMax);
    if (in != stdin)
    {
        if (fclose(in) != 0)
        {
            fprintf(stderr, "Ошибка закрытия входного файла\n");
        }
    }
    else
    {
        clearerr(stdin);
    }
    if (out != NULL)
    {
        if (fclose(out) != 0)
        {
            fprintf(stderr, "Ошибка закрытия output.txt\n");
        }
        else
        {
            printf("Файл output.txt закрыт\n");
        }
    }
}