#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---------- глобальное состояние игры ---------- */
static int ROWS, COLS, MINES_COUNT;
static int **mines;        /* -1 = мина, 0..8 = число мин вокруг */
static int **visible;      /* 0 = закрыто, 1 = открыто, 2 = флажок */
static int flags_placed = 0;
static int cells_opened = 0;
static int first_move    = 1;
static int game_over     = 0;
static int win           = 0;

/* ---------- создание / удаление матриц ---------- */
void init_game(int rows, int cols, int mines_total) {
    ROWS = rows;
    COLS = cols;
    MINES_COUNT = mines_total;

    mines   = malloc(ROWS * sizeof(int *));
    visible = malloc(ROWS * sizeof(int *));
    for (int i = 0; i < ROWS; i++) {
        mines[i]   = calloc(COLS, sizeof(int));
        visible[i] = calloc(COLS, sizeof(int));
    }

    flags_placed = 0;
    cells_opened = 0;
    first_move   = 1;
    game_over    = 0;
    win          = 0;
}

void free_game(void) {
    for (int i = 0; i < ROWS; i++) {
        free(mines[i]);
        free(visible[i]);
    }
    free(mines);
    free(visible);
}

/* ---------- подсчёт мин вокруг клетки (с проверкой границ) ---------- */
int count_neighbors_mines(int r, int c) {
    int count = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            int nr = r + dr, nc = c + dc;
            if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS) {
                if (mines[nr][nc] == -1) count++;
            }
        }
    }
    return count;
}

/* ---------- расстановка мин после первого хода ---------- */
void place_mines(int safe_r, int safe_c) {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            mines[i][j] = 0;

    int placed = 0;
    int max_attempts = ROWS * COLS * 20;
    int attempts = 0;

    /* не ставим мины в клетку и её соседей */
    while (placed < MINES_COUNT && attempts < max_attempts) {
        attempts++;
        int r = rand() % ROWS;
        int c = rand() % COLS;
        if (r == safe_r && c == safe_c) continue;
        if (abs(r - safe_r) <= 1 && abs(c - safe_c) <= 1) continue;
        if (mines[r][c] == -1) continue;
        mines[r][c] = -1;
        placed++;
    }
    /* fallback: исключаем только саму клетку */
    attempts = 0;
    while (placed < MINES_COUNT && attempts < max_attempts) {
        attempts++;
        int r = rand() % ROWS;
        int c = rand() % COLS;
        if (r == safe_r && c == safe_c) continue;
        if (mines[r][c] == -1) continue;
        mines[r][c] = -1;
        placed++;
    }

    /* считаем числа для всех не-минных клеток */
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            if (mines[i][j] != -1)
                mines[i][j] = count_neighbors_mines(i, j);
}

/* ---------- отрисовка поля ---------- */
void print_field(void) {
    printf("\n    ");
    for (int j = 0; j < COLS; j++) printf("%2d ", j);
    printf("\n");
    for (int i = 0; i < ROWS; i++) {
        printf("%2d  ", i);
        for (int j = 0; j < COLS; j++) {
            if (visible[i][j] == 0)      printf(" . ");
            else if (visible[i][j] == 2) printf(" F ");
            else {
                if (mines[i][j] == -1)      printf(" * ");
                else if (mines[i][j] == 0)  printf("   ");
                else                        printf(" %d ", mines[i][j]);
            }
        }
        printf("\n");
    }
    printf("mines=%d  flags=%d  opened=%d\n",
           MINES_COUNT, flags_placed, cells_opened);
}

/* ---------- рекурсивное открытие пустых областей ---------- */
void open_cell_recursive(int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return;
    if (visible[r][c] != 0) return;
    if (mines[r][c] == -1) return;

    visible[r][c] = 1;
    cells_opened++;

    if (mines[r][c] == 0) {
        for (int dr = -1; dr <= 1; dr++)
            for (int dc = -1; dc <= 1; dc++) {
                if (dr == 0 && dc == 0) continue;
                open_cell_recursive(r + dr, c + dc);
            }
    }
}

/* ---------- проверка победы ---------- */
void check_win(void) {
    int total_safe = ROWS * COLS - MINES_COUNT;
    if (cells_opened >= total_safe) {
        win = 1;
        game_over = 1;
    }
}

int main(void) {
    srand((unsigned)time(NULL));
    int rows, cols, mines_count;

    printf("=== MINESWEEPER ===\n");
    printf("Field size (rows cols), например 9 9: ");
    if (scanf("%d %d", &rows, &cols) != 2) return 1;
    if (rows <= 0 || cols <= 0 || rows > 100 || cols > 100) {
        printf("Недопустимый размер поля.\n");
        return 1;
    }
    printf("Number of mines: ");
    if (scanf("%d", &mines_count) != 1) return 1;
    if (mines_count < 0 || mines_count >= rows * cols - 1) {
        printf("Недопустимое число мин.\n");
        return 1;
    }

    init_game(rows, cols, mines_count);
    printf("Команды:  o - открыть,  f - флажок,  q - выход\n");

    while (!game_over) {
        print_field();
        char cmd;
        int r, c;
        printf("> ");
        if (scanf(" %c", &cmd) != 1) break;

        if (cmd == 'q') break;
        if (cmd != 'o' && cmd != 'f') { printf("Неизвестная команда.\n"); continue; }
        if (scanf("%d %d", &r, &c) != 2) continue;
        if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
            printf("Координаты вне поля.\n");
            continue;
        }

        if (cmd == 'f') {
            if (visible[r][c] == 1) { printf("Клетка уже открыта.\n"); continue; }
            if (visible[r][c] == 2) { visible[r][c] = 0; flags_placed--; }
            else                    { visible[r][c] = 2; flags_placed++; }
        } else { /* 'o' */
            if (visible[r][c] == 1 || visible[r][c] == 2) {
                printf("Клетка уже открыта или помечена.\n"); continue;
            }

            if (first_move) {
                place_mines(r, c);
                first_move = 0;
            }

            if (mines[r][c] == -1) {
                visible[r][c] = 1;
                game_over = 1;
                printf("\n*** BOOM! Вы попали на мину! ***\n");
                for (int i = 0; i < ROWS; i++)
                    for (int j = 0; j < COLS; j++)
                        if (mines[i][j] == -1) visible[i][j] = 1;
            } else {
                open_cell_recursive(r, c);
                check_win();
            }
        }
    }

    print_field();
    printf("\n=== СТАТИСТИКА ===\n");
    printf("Открыто клеток    : %d\n", cells_opened);
    printf("Поставлено флажков: %d\n", flags_placed);
    printf("Осталось мин      : %d\n", MINES_COUNT - flags_placed);
    printf("%s\n", win ? "РЕЗУЛЬТАТ: ПОБЕДА!" : "РЕЗУЛЬТАТ: ПОРАЖЕНИЕ");

    free_game();
    return 0;
}