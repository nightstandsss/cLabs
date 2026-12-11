#include <stdio.h>
#include "common.h"
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

static void add_expense(void) {
    if (expense_count >= MAX_EXPENSES) {
        printf("Достигнут максимум записей.\n");
        return;
    }

    printf("Дата (ДД.ММ.ГГГГ): ");
    scanf("%11s", expenses[expense_count].date);

    printf("Категория: ");
    scanf("%49s", expenses[expense_count].category);

    printf("Сумма: ");
    scanf("%lf", &expenses[expense_count].sum);

    expense_count++;
    recalculate();
    check_limits();
    printf("Запись добавлена.\n");
}

static void draw_bar(double percent) {
    int filled = (int)(percent / 100.0 * BAR_WIDTH + 0.5);
    if (filled > BAR_WIDTH) filled = BAR_WIDTH;
    if (filled < 0) filled = 0;

    printf("[");
    for (int i = 0; i < BAR_WIDTH; i++)
        printf(i < filled ? "█" : "░");
    printf("]");
}

static void show_summary(void) {
    recalculate();
    double total = total_balance();

    printf("\n");
    printf("%-20s %15s  %s  %5s\n",
           "категория", "сумма / лимит", "график", "%");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < category_count; i++) {
        double pct = 0;
        if (categories[i].limit > 0)
            pct = categories[i].spent / categories[i].limit * 100;
        else if (total > 0)
            pct = categories[i].spent / total * 100;

        if (categories[i].limit > 0)
            printf("%-20s %6.0f / %-6.0f  ",
                   categories[i].name,
                   categories[i].spent,
                   categories[i].limit);
        else
            printf("%-20s %6.0f / %-6s  ",
                   categories[i].name,
                   categories[i].spent, "---");

        draw_bar(pct);
        printf("  %3.0f%%\n", pct);
    }

    printf("------------------------------------------------------------\n");
    printf("итого %.0f\n", total);
    printf("\n");

    find_largest_expense();
}

static void set_limits_menu(void) {
    char name[MAX_NAME];
    double limit;

    printf("Введите категорию и лимит (0 для выхода):\n");
    while (scanf("%49s %lf", name, &limit) == 2 && limit > 0) {
        set_category_limit(name, limit);
        printf("Следующая (категория лимит): ");
    }
    recalculate();
    check_limits();
}

void menu(void) {
    int choice;

    do {
        printf("\n===== ЛИЧНЫЕ ФИНАНСЫ =====\n");
        printf("1. Добавить трату\n");
        printf("2. Показать сводку\n");
        printf("3. Установить лимиты\n");
        printf("4. Проверить лимиты\n");
        printf("5. Выйти\n");
        printf("Выбор: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: add_expense(); break;
            case 2: show_summary(); break;
            case 3: set_limits_menu(); break;
            case 4: recalculate(); check_limits(); break;
            case 5:
                save_budget("budget.txt");
                printf("До свидания!\n");
                break;
            default:
                printf("Неверный выбор.\n");
        }
    } while (choice != 5);
}