#include <stdio.h>
#include <string.h>
#include "finance.h"
#include "storage.h"
#include "stats.h"

static int read_int(const char *prompt, int *out) {
    char buf[128];
    char extra;
    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }
    if (sscanf(buf, "%d %c", out, &extra) != 1) {
        return 0;
    }
    return 1;
}

static int read_double(const char *prompt, double *out) {
    char buf[128];
    char extra;
    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }
    if (sscanf(buf, "%lf %c", out, &extra) != 1) {
        return 0;
    }
    return 1;
}

static int read_word(const char *prompt, char *out, int max_len) {
    char buf[128];
    char extra;
    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }
    char fmt[32];
    sprintf(fmt, "%%%ds %%c", max_len - 1);
    if (sscanf(buf, fmt, out, &extra) != 1) {
        return 0;
    }
    return 1;
}

int main(int argc, char *argv[]) {
    const char *filename = (argc > 1) ? argv[1] : "budget.txt";

    CategoryLimit limits[] = {
        {"еда", 5000.0},
        {"транспорт", 1500.0},
        {"развлечения", 1000.0},
        {"прочее", 2000.0}
    };
    int lim_count = 4;

    Expense list[MAX_RECORDS];
    int count = load_expenses(filename, list, MAX_RECORDS);

    while (1) {
        printf("\n=== Личные финансы ===\n");
        printf("1. Показать сводку и лимиты\n");
        printf("2. Показать все траты\n");
        printf("3. Добавить трату\n");
        printf("0. Сохранить и выйти\n");

        int choice = -1;
        if (!read_int("Выберите пункт: ", &choice)) {
            printf("[Ошибка] Введите число от 0 до 3.\n");
            continue;
        }

        if (choice == 1) {
            print_summary(list, count, limits, lim_count);
        } else if (choice == 2) {
            print_all_expenses(list, count);
        } else if (choice == 3) {
            if (count >= MAX_RECORDS) {
                printf("[Ошибка] Список переполнен.\n");
                continue;
            }

            Expense item;
            if (!read_word("Дата (например 2026-12-10): ", item.date, DATE_LEN)) {
                printf("[Ошибка] Некорректная дата.\n");
                continue;
            }
            if (!read_word("Категория (еда/транспорт/развлечения/прочее): ", item.category, CAT_LEN)) {
                printf("[Ошибка] Некорректная категория.\n");
                continue;
            }
            if (!read_double("Сумма (руб.): ", &item.amount) || item.amount <= 0.0) {
                printf("[Ошибка] Сумма должна быть положительным числом.\n");
                continue;
            }

            list[count] = item;
            count++;
            printf("Трата добавлена!\n");
        } else if (choice == 0) {
            if (save_expenses(filename, list, count)) {
                printf("Данные сохранены в '%s'. Выход.\n", filename);
            }
            break;
        } else {
            printf("[Ошибка] Неизвестный пункт меню.\n");
        }
    }

    return 0;
}
