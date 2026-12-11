#include "module1.h"
#include "module2.h"
#include "module4.h"

int main(void) {
    load_budget("budget.txt");
    recalculate();
    menu();
    return 0;
}