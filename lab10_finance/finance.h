#ifndef FINANCE_H
#define FINANCE_H

#define MAX_RECORDS 200
#define DATE_LEN 16
#define CAT_LEN 32

typedef struct {
    char date[DATE_LEN];
    char category[CAT_LEN];
    double amount;
} Expense;

typedef struct {
    char category[CAT_LEN];
    double limit;
} CategoryLimit;

#endif
