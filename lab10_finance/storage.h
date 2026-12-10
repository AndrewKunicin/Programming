#ifndef STORAGE_H
#define STORAGE_H

#include "finance.h"

int load_expenses(const char *filename, Expense list[], int max_count);
int save_expenses(const char *filename, const Expense list[], int count);

#endif
