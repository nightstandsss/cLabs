#include <stdio.h>
#include <string.h>
#include "common.h"
#include "module2.h"

int find_or_add_category(const char *name) {
    for (int i = 0; i < category_count; i++) {
        if (strcmp(categories[i].name, name) == 0)
            return i;
    }
    if (category_count < MAX_CATEGORIES) {
        strcpy(categories[category_count].name, name);
        categories[category_count].limit = 0;
        categories[category_count].spent = 0;
        return category_count++;
    }
    return -1;
}

void recalculate(void) {
    for (int i = 0; i < category_count; i++)
        categories[i].spent = 0;

    for (int i = 0; i < expense_count; i++) {
        int idx = find_or_add_category(expenses[i].category);
        if (idx >= 0)
            categories[idx].spent += expenses[i].sum;
    }
}

double total_balance(void) {
    double total = 0;
    for (int i = 0; i < expense_count; i++)
        total += expenses[i].sum;
    return total;
}

void find_largest_expense(void) {
    if (expense_count == 0) {
        printf("Нет записей.\n");
        return;
    }

    int max_idx = 0;
    for (int i = 1; i < expense_count; i++) {
        if (expenses[i].sum > expenses[max_idx].sum)
            max_idx = i;
    }

    printf("Самая крупная трата: %s — %.2f (%s)\n",
           expenses[max_idx].category,
           expenses[max_idx].sum,
           expenses[max_idx].date);
}