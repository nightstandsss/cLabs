#ifndef COMMON_H
#define COMMON_H

#define MAX_CATEGORIES 20
#define MAX_EXPENSES   1000
#define MAX_LINE       256
#define MAX_NAME       50
#define BAR_WIDTH      30

typedef struct {
    char date[12];
    char category[MAX_NAME];
    double sum;
} Expense;

typedef struct {
    char name[MAX_NAME];
    double limit;
    double spent;
} CategoryLimit;

extern Expense expenses[MAX_EXPENSES];
extern int expense_count;

extern CategoryLimit categories[MAX_CATEGORIES];
extern int category_count;

#endif 