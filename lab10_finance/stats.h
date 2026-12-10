#ifndef STATS_H
#define STATS_H

#include "finance.h"

void print_all_expenses(const Expense list[], int count);
void print_summary(const Expense list[], int count,
                   const CategoryLimit limits[], int lim_count);

#endif
