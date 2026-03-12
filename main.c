// main.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include "TP1Functions.h"

// Déclaration de la fonction runner
void run_instance(const char* filename);

int main(int argc, char** argv) {

    if (argc < 2) {
        printf("Usage:\n");
        printf("  %s <instance_file.csv>    -> Tester une instance\n", argv[0]);
        printf("  %s batch                  -> Lancer toutes les instances (1-100)\n", argv[0]);
        return 1;
    }

    // Mode batch : traiter toutes les instances
    if (strcmp(argv[1], "batch") == 0) {
        FILE* f_out = fopen("resultats.csv", "w");
        if (!f_out) {
            fprintf(stderr, "Erreur: impossible de créer resultats_tp3.csv\n");
            return 1;
        }

        fprintf(f_out, "ID;Serie;n;b;Val_Greedy;Time_G;Val_LP;Time_LP;Val_DP;Time_DP;Val_VP;Time_VP\n");

        for (int i = 1; i <= 100; i++) {
            char filename[64];
            sprintf(filename, "instance%d.csv", i);

            FILE* fin = fopen(filename, "r");
            if (!fin) continue;   // si le fichier n'existe pas, passer à la suivante

            dataSet data;
            data.solution = NULL;

            if (read_TP1_instance(fin, &data) != 0) {
                fclose(fin);
                continue;
            }
            fclose(fin); // bien fermer le fichier après lecture

            data.solution = (int*)calloc(data.n, sizeof(int));

            struct timeval start, end;
            char* serie = (i <= 50) ? "a (n fixe)" : "b (b fixe)";

            // Greedy
            gettimeofday(&start, NULL);
            int val_g = KP_greedy(&data);
            gettimeofday(&end, NULL);
            double time_g = (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_usec - start.tv_usec)/1e6;

            // LP
            gettimeofday(&start, NULL);
            double val_l = KP_LP(&data);
            gettimeofday(&end, NULL);
            double time_l = (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_usec - start.tv_usec)/1e6;

            // DP
            gettimeofday(&start, NULL);
            int val_d = KP_DP(&data);
            gettimeofday(&end, NULL);
            double time_d = (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_usec - start.tv_usec)/1e6;

            // TP3 : Variable Preprocessing
            gettimeofday(&start, NULL);
            int val_vp = KP_VP(&data);
            gettimeofday(&end, NULL);
            double time_vp = (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_usec - start.tv_usec)/1e6;

            // Écriture CSV
            fprintf(f_out, "%d;%s;%d;%d;%d;%.6f;%.2f;%.6f;%d;%.6f;%d;%.6f\n",
                    i, serie, data.n, data.b,
                    val_g, time_g,
                    val_l, time_l,
                    val_d, time_d,
                    val_vp, time_vp);

            free(data.c);
            free(data.a);
            free(data.solution);
        }

        fclose(f_out);
        printf("Fichier 'resultats.csv' généré.\n");
    }
    else { 
        // Mode instance unique
        run_instance(argv[1]);
    }

    return 0;
}