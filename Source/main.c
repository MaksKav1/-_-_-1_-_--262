#include <stdio.h>
#include <string.h>
#include <math.h>
#include "config.h"
#include "fileio.h"
/**
 * @brief Считывает строку с проверкой ее длины.
 * @param buffer Буфер для введенной строки.
 * @param size Размер буфера.
 * @return 1 при успехе, 0 при завершении ввода,
 * -1 при превышении допустимой длины.
 */
static int readLine(char buffer[], int size)
{
    int ch;
    if (fgets(buffer, size, stdin) == NULL)
    {
        return 0;
    }
    if (strchr(buffer, '\n') != NULL)
    {
        buffer[strcspn(buffer, "\n")] = '\0';
        return 1;
    }
    ch = getchar();
    if (ch == '\n' || ch == EOF)
    {
        return 1;
    }
    while (ch != '\n' && ch != EOF)
    {
        ch = getchar();
    }
    return -1;
}
int main(void)
{
    char filename[256] = "input.txt";
    char buffer[256];
    char extra;
    double dqMax = DQ_MAX;
    double newDQ;
    int choice;
    int saveToFile = 1;
    int outputMode;
    int result;
    while (1)
    {
        printf("\n===== ГЛАВНОЕ МЕНЮ =====\n");
        printf("1. Обработать файл измерений\n");
        printf("2. Изменить имя входного файла\n");
        printf("3. Изменить порог сигнализации\n");
        printf("4. Показать текущие настройки\n");
        printf("5. Ввод измерений с клавиатуры\n");
        printf("6. Изменить режим вывода\n");
        printf("0. Выход\n");
        printf("Ваш выбор: ");
        result = readLine(buffer, sizeof(buffer));
        if (result == 0)
        {
            break;
        }
        if (result == -1 ||
            sscanf(buffer, "%d %c", &choice, &extra) != 1)
        {
            fprintf(stderr, "Некорректный выбор пункта меню\n");
            continue;
        }
        switch (choice)
        {
            case 1:
                processFile(filename, dqMax, saveToFile);
                break;
            case 2:
                printf("Введите имя входного файла: ");
                result = readLine(buffer, sizeof(buffer));
                if (result == 0)
                {
                    return 0;
                }
                if (result == -1 ||
                    strlen(buffer) >= sizeof(filename))
                {
                    fprintf(stderr, "Слишком длинное имя файла\n");
                    break;
                }
                if (buffer[0] == '\0')
                {
                    fprintf(stderr, "Имя файла не может быть пустым\n");
                    break;
                }
                snprintf(filename, sizeof(filename), "%s", buffer);
                printf("Имя файла изменено: %s\n", filename);
                break;
            case 3:
                printf("Введите новый порог сигнализации: ");
                result = readLine(buffer, sizeof(buffer));
                if (result == 0)
                {
                    return 0;
                }
                if (result == -1 ||
                    sscanf(buffer, "%lf %c", &newDQ, &extra) != 1 ||
                    !isfinite(newDQ) || newDQ <= 0)
                {
                    fprintf(stderr, "Некорректное значение порога\n");
                    break;
                }
                dqMax = newDQ;
                printf("Новый порог: %.2f\n", dqMax);
                break;
            case 4:
                printf("\n===== ТЕКУЩИЕ НАСТРОЙКИ =====\n");
                printf("Входной файл: %s\n", filename);
                printf("Базовое значение Q0: %.2f\n", Q0);
                printf("Порог сигнализации: %.2f\n", dqMax);
                printf("Допустимый диапазон: %.2f - %.2f\n",
                       T_MIN, T_MAX);
                printf("Нормальный диапазон: %.2f - %.2f\n",
                       T_LOW, T_HIGH);
                printf("Количество измерений: %d\n",
                       MAX_MEASUREMENTS);
                printf("Интервал статистики: Q[%d..%d]\n",
                       STAT_START, STAT_END);
                printf("Режим вывода: %s\n",
                       saveToFile ? "Экран и файл" : "Только экран");
                break;
            case 5:
                processFile("-", dqMax, saveToFile);
                break;
            case 6:
                printf("0. Только экран\n");
                printf("1. Экран и файл\n");
                printf("Выберите режим: ");
                result = readLine(buffer, sizeof(buffer));
                if (result == 0)
                {
                    return 0;
                }
                if (result == -1 ||
                    sscanf(buffer, "%d %c", &outputMode, &extra) != 1 ||
                    (outputMode != 0 && outputMode != 1))
                {
                    fprintf(stderr, "Некорректный режим вывода\n");
                    break;
                }
                saveToFile = outputMode;
                printf("Режим вывода изменен\n");
                break;
            case 0:
                printf("Завершение программы\n");
                return 0;
            default:
                fprintf(stderr, "Неверный номер пункта меню\n");
                break;
        }
    }
    return 0;
}
