#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int fMax(int n, int a[n]){
    int max = a[0];
    for (int i = 0; i < n; i++){
        if (abs(max) < abs(a[i])) max = a[i];
    }
    return max;
} 


void print_arr(int n, const int values[n], const char title[]) {
    printf("%s: ", title);
    for (int i = 0; i < n; i++) {
        printf("%d ", values[i]);
    }
    printf("\n");
}


void normalize(int n, int a[n], double coef){
    for (int i = 0; i < n; i++){
        a[i] = round(coef*a[i]);
    }
    print_arr(n, a, "Нормированный массив");
}


void overNormalize(int n, int a[n], double coef){
    int c = 0;
    for (int i = 0; i < n; i++){
        if (round(coef*a[i])> 32767) c++;
    }
    printf("Отсчётов срезано, если применить усиление дважды: %d\n", c);
}


int main(){
    int x[16] = {120, -3400, 8000, -12000, 500, -10700, 15000, -9000, 300, -150, 6000, -3000, 900, -400, 1100, -250};
    
    int max = fMax((sizeof(x)/sizeof(x[0])), x);
    double factor = pow(10, 2);
    double coef = round((32767.0/ max) * factor) / factor;
    printf("Коэффициент усиления: %.2f\n", coef); 

    normalize((sizeof(x)/sizeof(x[0])), x, coef);

    overNormalize((sizeof(x)/sizeof(x[0])), x, coef);
    
    return 0;
}

// int rand_range(int min, int max) {
//     return min + rand() % (max - min + 1);
// }


// int main(){
//     srand(time(NULL));
//     int iq[N];
//     long k = 0;
//     for (int i = 0; i < N; i++) {
//         iq[i] = rand_range(-32768, 32767);
//     }
//     int max = iq[0], n = 0;
//     for (int i = 0; i < (N/2); i++){
//         printf("s[%d] = %d + j*(%d)\n", i, iq[i*2], iq[i*2+1]);
//         k += iq[i*2]*iq[i*2]+iq[i*2+1]*iq[i*2+1];
//         if (iq[i*2]> max){
//             max = iq[i*2];
//             n = i*2;
//         }
//     } 
//     printf("Энергия сигнала = %ld\n", k);
//     printf("Максимальный элемент: %d\nИндекс максимального элемента: %d\n", max, n);


//     return 0;
// }

// void selection_sort(int size, int arr[size]) {
//     for (int i = 0; i < size - 1; i++) {
//         int min_index = i;
//         for (int j = i + 1; j < size; j++) {
//             if (arr[j] < arr[min_index]) {
//                 min_index = j;
//             }
//         }
//         int tmp = arr[i];
//         arr[i] = arr[min_index];
//         arr[min_index] = tmp;
//     }
// }