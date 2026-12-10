#include <stdio.h>
#include <string.h>
#include "stats.h"

static void print_utf8_padded(const char *s, int width) {
    int chars = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        unsigned char c = (unsigned char)s[i];
        if ((c & 0xC0) != 0x80) {
            chars++;
        }
    }
    printf("%s", s);
    for (int i = chars; i < width; i++) {
        putchar(' ');
    }
}

static void print_bar(double percent) {
    int filled = (int)(percent / 5.0);
    if (filled > 20) filled = 20;
    if (filled < 0) filled = 0;

    putchar('[');
    for (int i = 0; i < 20; i++) {
        if (i < filled) putchar('#');
        else putchar('.');
    }
    putchar(']');
}

void print_all_expenses(const Expense list[], int count) {
    if (count == 0) {
        printf("\nСписок трат пуст.\n");
        return;
    }

    printf("\n--- Все записи (%d) ---\n", count);
    for (int i = 0; i < count; i++) {
        printf("%2d. %-12s | ", i + 1, list[i].date);
        print_utf8_padded(list[i].category, 14);
        printf(" | %.2f руб.\n", list[i].amount);
    }
}

void print_summary(const Expense list[], int count,
                   const CategoryLimit limits[], int lim_count) {
    if (count == 0) {
        printf("\nНет данных для подсчета статистики.\n");
        return;
    }

    double total = 0.0;
    int max_idx = 0;

    for (int i = 0; i < count; i++) {
        total += list[i].amount;
        if (list[i].amount > list[max_idx].amount) {
            max_idx = i;
        }
    }

    printf("\n=== Сводка по категориям и лимитам ===\n");
    print_utf8_padded("Категория", 15);
    printf(" | Сумма / Лимит     | График                 | Процент\n");
    printf("------------------------------------------------------------------------\n");

    double known_sum = 0.0;
    for (int k = 0; k < lim_count; k++) {
        double cat_sum = 0.0;
        for (int i = 0; i < count; i++) {
            if (strcmp(list[i].category, limits[k].category) == 0) {
                cat_sum += list[i].amount;
            }
        }
        known_sum += cat_sum;

        double percent = (limits[k].limit > 0.0) ? (cat_sum / limits[k].limit) * 100.0 : 0.0;
        double left = limits[k].limit - cat_sum;

        print_utf8_padded(limits[k].category, 15);
        printf(" | %7.0f / %-7.0f | ", cat_sum, limits[k].limit);
        print_bar(percent);
        printf(" | %5.1f%%", percent);

        if (left < 0.0) {
            printf("  [ПРЕВЫШЕН ЛИМИТ на %.0f!]", -left);
        } else {
            printf("  (остаток: %.0f)", left);
        }
        printf("\n");
    }

    double other_sum = total - known_sum;
    if (other_sum > 0.001) {
        print_utf8_padded("без_лимита", 15);
        printf(" | %7.0f / -       |\n", other_sum);
    }

    printf("------------------------------------------------------------------------\n");
    printf("Итого потрачено: %.2f руб.\n", total);
    printf("Самая крупная трата: %.2f руб. (%s, %s)\n",
           list[max_idx].amount, list[max_idx].category, list[max_idx].date);
}
