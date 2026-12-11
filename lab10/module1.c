#include <stdio.h>
#include <string.h>
#include "common.h"
#include "module1.h"

void load_budget(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Файл %s не найден, начинаем с нуля.\n", filename);
        return;
    }

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) == 0) continue;

        Expense e;
        if (sscanf(line, "%11s %49s %lf", e.date, e.category, &e.sum) == 3) {
            if (expense_count < MAX_EXPENSES)
                expenses[expense_count++] = e;
        }
    }
    fclose(f);
    printf("Загружено записей: %d\n", expense_count);
}

void save_budget(const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Ошибка записи в %s\n", filename);
        return;
    }

    for (int i = 0; i < expense_count; i++) {
        fprintf(f, "%s %s %.2f\n",
                expenses[i].date,
                expenses[i].category,
                expenses[i].sum);
    }
    fclose(f);
    printf("Данные сохранены в %s\n", filename);
}