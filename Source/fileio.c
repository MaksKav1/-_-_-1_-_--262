#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <stdbool.h>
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
                     bool first, ProcessState state)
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
int processStream(FILE *in, FILE *out, double dqMax)
{
    double x;
    double q;
    double previousQ = Q0;
    Statistics stats = {0};
    bool first = true;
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
            return 0;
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
            return 0;
        }
        if (out != NULL)
        {
            if (!printMeasurement(out, record, x, q,
                                  previousQ, first, state))
            {
                fprintf(stderr, "Ошибка записи результатов\n");
                return 0;
            }
        }
        if (n >= STAT_START && n <= STAT_END)
        {
            stats = updateStatistics(stats, q);
        }
        n++;
        previousQ = q;
        first = false;
    }
    if (record == 0)
    {
        fprintf(stderr, "Входной поток пуст\n");
        return 0;
    }
    printf("\n===== РЕЗУЛЬТАТЫ ОБРАБОТКИ =====\n");
    printf("Всего записей: %d\n", record);
    printf("Обработано измерений: %d\n", n);
    printf("Ошибочных записей: %d\n", errors);
    if (n != MAX_MEASUREMENTS)
    {
        fprintf(stderr, "Внимание: требуется 50 показаний\n");
    }
    if (stats.count != STAT_END - STAT_START + 1)
    {
        fprintf(stderr,
                "Недостаточно данных для статистики\n");
        return 1;
    }
    stats = calculateStatistics(stats);
    if (!printStatistics(stdout, stats))
    {
        fprintf(stderr, "Ошибка вывода статистики\n");
        return 0;
    }
    if (out != NULL)
    {
        if (!printStatistics(out, stats))
        {
            fprintf(stderr, "Ошибка записи статистики\n");
            return 0;
        }
    }
    return 1;
}
int processFile(const char filename[], double dqMax,
                int saveToFile)
{
    FILE *in;
    FILE *out = NULL;
    int result;
    if (saveToFile &&
        (strcmp(filename, "output.txt") == 0 ||
         strcmp(filename, "./output.txt") == 0))
    {
        fprintf(stderr, "Входной и выходной файлы совпадают\n");
        return 0;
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
            return 0;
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
            return 0;
        }
    }
    result = processStream(in, out, dqMax);
    if (in != stdin)
    {
        if (fclose(in) != 0)
        {
            fprintf(stderr, "Ошибка закрытия входного файла\n");
            result = 0;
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
            result = 0;
        }
        else if (result)
        {
            printf("Результаты записаны в output.txt\n");
        }
    }
    return result;
}
