#include <stdio.h>
#include <math.h>
#include <string.h>
#include "config.h"
#include "fileio.h"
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
    printf("Программа мониторинга температуры реактора.\n");
    printf("Преобразование температуры X в показатель Q.\n");
    do
    {
        printf("\n===== МОНИТОРИНГ РЕАКТОРА =====\n");
        printf("1. Обработать файл измерений\n");
        printf("2. Изменить имя входного файла\n");
        printf("3. Изменить порог сигнализации\n");
        printf("4. Показать текущие настройки\n");
        printf("5. Ввод измерений с клавиатуры\n");
        printf("6. Изменить режим вывода\n");
        printf("0. Выход\n");
        printf("Ваш выбор: ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            break;
        }
        if (sscanf(buffer, "%d %c", &choice, &extra) != 1)
        {
            fprintf(stderr, "Ошибка ввода\n");
            choice = -1;
            continue;
        }
        switch (choice)
        {
            case 1:
                processFile(filename, dqMax, saveToFile);
                break;
            case 2:
                printf("Введите имя файла: ");
                if (fgets(buffer, sizeof(buffer), stdin) != NULL)
                {
                    buffer[strcspn(buffer, "\n")] = '\0';
                    if (strlen(buffer) > 0)
                    {
                        strcpy(filename, buffer);
                        printf("Имя файла изменено\n");
                    }
                    else
                    {
                        fprintf(stderr, "Ошибка имени файла\n");
                    }
                }
                break;
            case 3:
                printf("Введите новый порог: ");
                if (fgets(buffer, sizeof(buffer), stdin) != NULL)
                {
                    if (sscanf(buffer, "%lf %c", &newDQ, &extra) == 1
                        && isfinite(newDQ) && newDQ > 0)
                    {
                        dqMax = newDQ;
                        printf("Порог изменён\n");
                    }
                    else
                    {
                        fprintf(stderr, "Некорректное значение порога\n");
                    }
                }
                break;
            case 4:
                printf("\n===== НАСТРОЙКИ =====\n");
                printf("Входной файл: %s\n", filename);
                printf("Базовое значение Q0: %.2f\n", Q0);
                printf("Порог сигнализации: %.2f\n", dqMax);
                printf("Диапазон температуры: %.2f - %.2f\n",
                       T_MIN, T_MAX);
                printf("Нормальный диапазон: %.2f - %.2f\n",
                       T_LOW, T_HIGH);
                printf("Режим вывода: %s\n",
                       saveToFile ? "Экран и файл" : "Только экран");
                break;
            case 5:
                processFile("-", dqMax, saveToFile);
                break;
            case 6:
                printf("0. Только экран\n");
                printf("1. Экран и файл\n");
                printf("Выберите режим вывода: ");
                if (fgets(buffer, sizeof(buffer), stdin) != NULL)
                {
                    if (sscanf(buffer, "%d %c", &outputMode, &extra) == 1
                        && (outputMode == 0 || outputMode == 1))
                    {
                        saveToFile = outputMode;
                        printf("Режим вывода изменён\n");
                    }
                    else
                    {
                        fprintf(stderr, "Неверный режим вывода\n");
                    }
                }
                break;
            case 0:
                printf("Завершение программы\n");
                break;
            default:
                fprintf(stderr, "Неверный пункт меню\n");
                break;
        }
    } while (choice != 0);
    return 0;
}