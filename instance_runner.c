#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include "TP1Functions.h"

void run_instance(const char* filename){
    dataSet data;
    FILE* fin=fopen(filename,"r");
    if(!fin || read_TP1_instance(fin,&data)!=0){
        fprintf(stderr,"Erreur: impossible de lire %s\n",filename);
        return;
    }
    fclose(fin);
    data.solution=(int*)calloc(data.n,sizeof(int));

    struct timeval start,end;
    double time_taken;

    gettimeofday(&start,NULL);
    int lv_g=KP_greedy(&data);
    gettimeofday(&end,NULL);
    time_taken=(end.tv_sec-start.tv_sec)+1e-6*(end.tv_usec-start.tv_usec);
    printf("Glouton         | %d      | %.6f\n",lv_g,time_taken);

    gettimeofday(&start,NULL);
    double lv_l=KP_LP(&data);
    gettimeofday(&end,NULL);
    time_taken=(end.tv_sec-start.tv_sec)+1e-6*(end.tv_usec-start.tv_usec);
    printf("Relaxation LP   | %.2f   | %.6f\n",lv_l,time_taken);

    gettimeofday(&start,NULL);
    int lv_d=KP_DP(&data);
    gettimeofday(&end,NULL);
    time_taken=(end.tv_sec-start.tv_sec)+1e-6*(end.tv_usec-start.tv_usec);
    printf("Programm. Dyn.  | %d      | %.6f\n",lv_d,time_taken);

    gettimeofday(&start,NULL);
    int lv_vp=KP_VP(&data);
    gettimeofday(&end,NULL);
    time_taken=(end.tv_sec-start.tv_sec)+1e-6*(end.tv_usec-start.tv_usec);
    printf("Variable Preproc| %d      | %.6f\n",lv_vp,time_taken);

    printf("----------------------------------------\n");
    printf("Gap LP-DP       | %.2f (%.2f%%)\n", lv_l-lv_d, 100.0*(lv_l-lv_d)/lv_l);
    printf("Gap Greedy-DP   | %d (%.2f%%)\n", lv_d-lv_g, 100.0*(double)(lv_d-lv_g)/lv_d);
    printf("Gap VP-DP       | %d (%.2f%%)\n", lv_vp-lv_d, 100.0*(double)(lv_vp-lv_d)/lv_d);

    free(data.c); free(data.a); free(data.solution);
}