#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    char name[64];

    // SERIE A : n=100 fixe, b varie (ID 1 à 50)
    for (int i = 1; i <= 50; i++) {
        int n = 100;
        int b = 20 * i; // b va de 20 à 1000
        sprintf(name, "instance%d.csv", i);
        FILE* f = fopen(name, "w");
        fprintf(f, "%d,%d\n", n, b);
        for (int j = 0; j < n; j++) 
            fprintf(f, "%d,%d\n", 1+rand()%100, 1+rand()%100);
        fclose(f);
    }

    // SERIE B : b=1000 fixe, n varie (ID 51 à 100)
    for (int i = 51; i <= 100; i++) {
        int n = (i - 50) * 2; // n va de 2 à 100
        int b = 1000;
        sprintf(name, "instance%d.csv", i);
        FILE* f = fopen(name, "w");
        fprintf(f, "%d,%d\n", n, b);
        for (int j = 0; j < n; j++) 
            fprintf(f, "%d,%d\n", 1+rand()%100, 1+rand()%100);
        fclose(f);
    }
    printf("100 instances générées (1-50: n fixe, 51-100: b fixe)\n");
    return 0;
}