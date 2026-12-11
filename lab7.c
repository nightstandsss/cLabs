#include <stdio.h>
#include <string.h>
#include <ctype.h>

void printLetters(char *str) {
    int symbols[128] = {0};
    int len = strlen(str);

    for (int i = 0; i < len; i++) {
        char ch = tolower(str[i]);
        symbols[ch]++;
    }

    printf("Символы, встречающиеся 1 раз: ");
    int found = 0;
    for (int i = 0; i < len; i++) {
        char ch = str[i];
        if (symbols[ch] == 1) {
            putchar(ch);
            found ++;
        }
    }
    if (found == 0) {
        puts("нет таких символов");
    }else{
        printf("\nКоличество уникальных символов: %d \n", found);
    }
}

int main() {
    char text[100];
    printf("Введите строку: ");
    scanf("%s", text);
    printLetters(text);

    return 0;
}