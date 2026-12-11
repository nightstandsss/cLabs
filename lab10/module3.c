#include <stdio.h>
#include "common.h"
#include "module2.h"
#include "module3.h"

void set_category_limit(const char *name, double limit) {
    int idx = find_or_add_category(name);
    if (idx >= 0) {
        categories[idx].limit = limit;
        printf("Лимит для '%s' установлен: %.2f\n", name, limit);
    }
}

void check_limits(void) {
    int warning = 0;
    for (int i = 0; i < category_count; i++) {
        if (categories[i].limit > 0 &&
            categories[i].spent > categories[i].limit) {
            printf("⚠ ПРЕДУПРЕЖДЕНИЕ: категория '%s' — "
                   "потрачено %.2f, лимит %.2f "
                   "(превышение на %.2f)\n",
                   categories[i].name,
                   categories[i].spent,
                   categories[i].limit,
                   categories[i].spent - categories[i].limit);
            warning = 1;
        }
    }
    if (!warning)
        printf("Все категории в пределах лимита.\n");
}