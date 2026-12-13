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
    if (fprintf(out,
                "\nИзмерение №%d\n"
                "Температура X = %.2f\n"
                "Показатель Q = %.2f\n",
                record, x, q) < 0)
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
    return fprintf(out, "STATE: %s\n", stateName) >= 0;
}
int printSummary(int record, int processed, int errors)
{
    if (printf("\n===== РЕЗУЛЬТАТЫ ОБРАБОТКИ =====\n"
               "Всего записей: %d\n"
               "Обработано измерений: %d\n"
               "Ошибочных записей: %d\n",
               record, processed, errors) < 0)
    {
        fprintf(stderr, "Ошибка вывода итоговой сводки\n");
        return 0;
    }
    if (processed != MAX_MEASUREMENTS)
    {
        fprintf(stderr, "Внимание: требуется %d показаний\n",
                MAX_MEASUREMENTS);
    }
    return 1;
}
int processRecord(FILE *out, int readResult, double x,
                  double dqMax, StreamContext *context)
{
    double q;
    ProcessState state;
    context->record++;
    if (readResult == -1)
    {
        fprintf(stderr,
                "Запись №%d: некорректные данные\n",
                context->record);
        context->errors++;
        return 1;
    }
    if (x < T_MIN || x > T_MAX)
    {
        fprintf(stderr,
                "Запись №%d: температура вне диапазона\n",
                context->record);
        context->errors++;
        return 1;
    }
    q = calculateQ(x);
    state = determineState(x, q,
                           context->previousQ,
                           context->first, dqMax);
    if (!printMeasurement(stdout, context->record, x, q,
                          context->previousQ,
                          context->first, state) ||
        (out != NULL &&
         !printMeasurement(out, context->record, x, q,
                           context->previousQ,
                           context->first, state)))
    {
        fprintf(stderr, "Ошибка вывода или записи результатов\n");
        return 0;
    }
    if (context->processed >= STAT_START &&
        context->processed <= STAT_END)
    {
        context->stats = updateStatistics(context->stats, q);
    }
    context->processed++;
    context->previousQ = q;
    context->first = false;
    return 1;
}
int printFinalStatistics(FILE *out, Statistics stats)
{
    if (stats.count != STAT_END - STAT_START + 1)
    {
        fprintf(stderr,
                "Недостаточно данных для статистики\n");
        return 1;
    }
    stats = calculateStatistics(stats);
    if (!printStatistics(stdout, stats) ||
        (out != NULL && !printStatistics(out, stats)))
    {
        fprintf(stderr, "Ошибка вывода или записи статистики\n");
        return 0;
    }
    return 1;
}
int processStream(FILE *in, FILE *out, double dqMax)
{
    double x = 0.0;
    int result;
    StreamContext context = {0};
    context.previousQ = Q0;
    context.first = true;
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
        if (!processRecord(out, result, x, dqMax, &context))
        {
            return 0;
        }
    }
    if (context.record == 0)
    {
        fprintf(stderr, "Входной поток пуст\n");
        return 0;
    }
    if (!printSummary(context.record,
                      context.processed,
                      context.errors))
    {
        return 0;
    }
    return printFinalStatistics(out, context.stats);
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
