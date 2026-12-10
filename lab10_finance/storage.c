#include <stdio.h>
#include <string.h>
#include "storage.h"

static int is_blank_line(const char *s) {
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] != ' ' && s[i] != '\t' && s[i] != '\n' && s[i] != '\r') {
            return 0;
        }
        i++;
    }
    return 1;
}

int load_expenses(const char *filename, Expense list[], int max_count) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("[Внимание] Файл '%s' не найден. Начинаем с пустого списка.\n", filename);
        return 0;
    }

    char line[256];
    int line_num = 0;
    int count = 0;
    int bad_lines = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        line_num++;
        if (is_blank_line(line)) {
            continue;
        }

        line[strcspn(line, "\r\n")] = '\0';

        char date[DATE_LEN];
        char category[CAT_LEN];
        double amount = 0.0;
        char extra;

        int parsed = sscanf(line, "%15s %31s %lf %c", date, category, &amount, &extra);
        if (parsed != 3) {
            printf("[Ошибка] Строка %d пропущена (битая строка или буквы вместо числа): \"%s\"\n",
                   line_num, line);
            bad_lines++;
            continue;
        }

        if (amount <= 0.0) {
            printf("[Ошибка] Строка %d пропущена (сумма должна быть больше 0): \"%s\"\n",
                   line_num, line);
            bad_lines++;
            continue;
        }

        if (count >= max_count) {
            printf("[Внимание] Достигнут лимит записей (%d).\n", max_count);
            break;
        }

        strcpy(list[count].date, date);
        strcpy(list[count].category, category);
        list[count].amount = amount;
        count++;
    }

    fclose(f);

    if (count == 0) {
        printf("[Внимание] Файл '%s' пуст или не содержит корректных записей.\n", filename);
    } else {
        printf("Загружено записей из '%s': %d (пропущено с ошибками: %d)\n",
               filename, count, bad_lines);
    }

    return count;
}

int save_expenses(const char *filename, const Expense list[], int count) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("[Ошибка] Не удалось открыть '%s' для записи.\n", filename);
        return 0;
    }

    for (int i = 0; i < count; i++) {
        fprintf(f, "%s %s %.2f\n", list[i].date, list[i].category, list[i].amount);
    }

    fclose(f);
    return 1;
}
