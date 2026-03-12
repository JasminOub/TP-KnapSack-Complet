#include "TP1Functions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

/* ---------------------------------------------------------
   Structure pour le tri par efficacité (c/a)
--------------------------------------------------------- */
typedef struct {
    int index;      
    double ratio;   
} ItemRatio;

/* ---------------------------------------------------------
   Comparateur pour qsort (ordre décroissant)
--------------------------------------------------------- */
int compareItems(const void *a, const void *b) {
    ItemRatio *ia = (ItemRatio *)a;
    ItemRatio *ib = (ItemRatio *)b;
    if (ib->ratio > ia->ratio) return 1;
    if (ib->ratio < ia->ratio) return -1;
    return 0;
}

/* ---------------------------------------------------------
   Lecture instance CSV
--------------------------------------------------------- */
int read_TP1_instance(FILE* fin, dataSet* dsptr) {
    if (fscanf(fin, "%d,%d\n", &(dsptr->n), &(dsptr->b)) != 2)
        return -1;
    int n = dsptr->n;
    dsptr->c = (int*)malloc(sizeof(int) * n);
    dsptr->a = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) {
        if (fscanf(fin, "%d,%d\n", &(dsptr->c[i]), &(dsptr->a[i])) != 2)
            break;
    }
    dsptr->solution = NULL;
    return 0;
}

/* ---------------------------------------------------------
   Algorithme Glouton
--------------------------------------------------------- */
int KP_greedy(dataSet* dsptr) {
    int n = dsptr->n;
    int remaining = dsptr->b;
    int total_value = 0;
    ItemRatio items[n];
    for (int i = 0; i < n; i++) {
        items[i].index = i;
        items[i].ratio = (dsptr->a[i] > 0) ? (double)dsptr->c[i] / dsptr->a[i] : 1e18;
    }
    qsort(items, n, sizeof(ItemRatio), compareItems);
    for (int i = 0; i < n; i++) {
        int idx = items[i].index;
        if (dsptr->a[idx] <= remaining) {
            remaining -= dsptr->a[idx];
            total_value += dsptr->c[idx];
        }
    }
    return total_value;
}

/* ---------------------------------------------------------
   Relaxation Linéaire
--------------------------------------------------------- */
double KP_LP(dataSet* dsptr) {
    int n = dsptr->n;
    int remaining = dsptr->b;
    double total_value = 0.0;
    ItemRatio items[n];
    for (int i = 0; i < n; i++) {
        items[i].index = i;
        items[i].ratio = (dsptr->a[i] > 0) ? (double)dsptr->c[i] / dsptr->a[i] : 1e18;
    }
    qsort(items, n, sizeof(ItemRatio), compareItems);
    for (int i = 0; i < n; i++) {
        int idx = items[i].index;
        if (dsptr->a[idx] <= remaining) {
            remaining -= dsptr->a[idx];
            total_value += dsptr->c[idx];
        } else {
            total_value += (double)remaining * items[i].ratio;
            break;
        }
    }
    return total_value;
}

/* ---------------------------------------------------------
   Programmation Dynamique
--------------------------------------------------------- */
int KP_DP(dataSet* dsptr) {
    int n = dsptr->n;
    int capacity = dsptr->b;
    
    ItemRatio* items = (ItemRatio*)malloc(n * sizeof(ItemRatio));
    for (int i = 0; i < n; i++) {
        items[i].index = i;
        items[i].ratio = (dsptr->a[i] > 0) ? (double)dsptr->c[i] / dsptr->a[i] : 1e18;
    }
    qsort(items, n, sizeof(ItemRatio), compareItems);
    
    int* Z = (int*)calloc(capacity + 1, sizeof(int));
    int* D = (int*)calloc(capacity + 1, sizeof(int));
    
    for (int k = 0; k < n; k++) {
        int idx = items[k].index;
        int w = dsptr->a[idx];
        int v = dsptr->c[idx];
        
        int* Z_prime = (int*)malloc((capacity + 1) * sizeof(int));
        memcpy(Z_prime, Z, (capacity + 1) * sizeof(int));
        
        for (int y = w; y <= capacity; y++) {
            int candidate = Z_prime[y - w] + v;
            if (candidate > Z[y]) {
                Z[y] = candidate;
                D[y] = k + 1;
            }
        }
        free(Z_prime);
    }
    
    if (dsptr->solution == NULL)
        dsptr->solution = (int*)calloc(n, sizeof(int));
    else
        for (int j = 0; j < n; j++) dsptr->solution[j] = 0;
    
    int y = capacity;
    while (y > 0) {
        while (y > 0 && Z[y] == Z[y - 1]) y--;
        if (y == 0) break;
        int k_tri = D[y];
        if (k_tri > 0) {
            int idx_orig = items[k_tri - 1].index;
            dsptr->solution[idx_orig] = 1;
            y -= dsptr->a[idx_orig];
        }
    }
    
    int opt = Z[capacity];
    free(Z); free(D); free(items);
    return opt;
}

/* ---------------------------------------------------------
   Variable Preprocessing (TP3)
--------------------------------------------------------- */
int KP_VP(dataSet* dsptr) {
    int n = dsptr->n;
    int b = dsptr->b;

    if (n <= 0 || b <= 0) {
        printf("KP_VP: instance vide ou capacité nulle\n");
        return 0;
    }

    // 1. Déterminer une solution réalisable (Glouton)
    int z_tilde = KP_greedy(dsptr);

    // 2. Résoudre la relaxation linéaire
    double z_bar = KP_LP(dsptr);

    // --- Tri des items par ratio c/a ---
    typedef struct {
        int index;
        double ratio;
    } ItemRatio;

    ItemRatio* items = (ItemRatio*)malloc(n * sizeof(ItemRatio));
    for (int i = 0; i < n; i++) {
        items[i].index = i;
        items[i].ratio = (dsptr->a[i] > 0) ? (double)dsptr->c[i] / dsptr->a[i] : 0.0;
    }

    // Tri décroissant
    for (int i = 0; i < n-1; i++) {
        for (int j = i+1; j < n; j++) {
            if (items[j].ratio > items[i].ratio) {
                ItemRatio tmp = items[i];
                items[i] = items[j];
                items[j] = tmp;
            }
        }
    }

    // 3. Trouver l'indice critique p
    int p = n-1; // par défaut
    int sum_a = 0;
    for (int i = 0; i < n; i++) {
        sum_a += dsptr->a[items[i].index];
        if (sum_a >= b) {
            p = i;
            break;
        }
    }

    double ratio_p = (dsptr->a[items[p].index] > 0) ?
                     (double)dsptr->c[items[p].index] / dsptr->a[items[p].index] : 0.0;

    // 4. Preprocessing
    bool* variable_eliminee = (bool*)calloc(n, sizeof(bool));
    int* valeur_fixee = (int*)calloc(n, sizeof(int));
    int b_reduit = b;
    int profit_fixe = 0;

    for (int j = 0; j < n; j++) {
        int idx = items[j].index;
        double cj_bar = fabs((double)dsptr->c[idx] - (ratio_p * dsptr->a[idx]));

        if (cj_bar >= (z_bar - (double)z_tilde)) {
            variable_eliminee[idx] = true;
            if (j <= p - 1) { // fixée à 1
                valeur_fixee[idx] = 1;
                b_reduit -= dsptr->a[idx];
                profit_fixe += dsptr->c[idx];
            } else { // fixée à 0
                valeur_fixee[idx] = 0;
            }
        }
    }

    // 5. Construire le sous-problème réduit
    dataSet PR;
    PR.b = (b_reduit > 0) ? b_reduit : 0;

    int n_PR = 0;
    for (int i = 0; i < n; i++) if (!variable_eliminee[i]) n_PR++;
    PR.n = n_PR;

    PR.c = (int*)malloc(sizeof(int) * n_PR);
    PR.a = (int*)malloc(sizeof(int) * n_PR);
    PR.solution = (int*)calloc(n_PR, sizeof(int));

    int curr = 0;
    for (int i = 0; i < n; i++) {
        if (!variable_eliminee[i]) {
            PR.c[curr] = dsptr->c[i];
            PR.a[curr] = dsptr->a[i];
            curr++;
        }
    }

    // 6. Résolution finale
    int z_final = profit_fixe + KP_DP(&PR);

    // printf("KP_VP: valeur optimale après réduction = %d\n", z_final);

    // Libération mémoire
    free(variable_eliminee);
    free(valeur_fixee);
    free(PR.c);
    free(PR.a);
    free(PR.solution);
    free(items);

    return z_final;
}