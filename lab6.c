#include <stdio.h>
#include <stdbool.h>

#define maxN 3


double calculDet(double m[maxN][maxN], int n) {
    if (n == 2) {
        return m[0][0] * m[1][1] - m[0][1] * m[1][0];
    } else if (n == 3) {
        return m[0][0] * m[1][1] * m[2][2] +
               m[0][1] * m[1][2] * m[2][0] +
               m[0][2] * m[1][0] * m[2][1] -
               m[0][2] * m[1][1] * m[2][0] -
               m[0][0] * m[1][2] * m[2][1] -
               m[0][1] * m[1][0] * m[2][2];
    }
}


void cramer(double A[maxN][maxN], double B[maxN], int n) {
    double detA = calculDet(A, n);
    if (detA == 0.0) {
        printf("Определитель равен 0. Система не имеет решения.\n");
        return;
    }
    double m[maxN][maxN];
    double X[maxN];
    for (int col = 0; col < n; col++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                m[i][j] = A[i][j];
            }
        }
        for (int i = 0; i < n; i++) {
            m[i][col] = B[i];
        }
        double detM = calculDet(m, n);

        X[col] = detM / detA;
    }
    printf("Решение СЛАУ:\n");
        for (int i = 0; i < n; i++) {
            printf("x[%d] = %.4f\n", i + 1, X[i]);
        }
    return;
}

int main() {
    int n = 3;
    double A[maxN][maxN] = {
        {3, 2, 1},
        {6, 5, 4},
        {9, 8, 7}
    };
    double B[maxN] = {1, -2, 3};
    cramer(A, B, n);

    return 0;
}

}
