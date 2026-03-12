#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <math.h>
#include <errno.h>
#include <time.h>
#include <assert.h>
#include <stdbool.h>

typedef struct dataSet 
{
    int n;
    int b;
    int* c;
    int* a;
    int* solution;
    
} dataSet;

int read_TP1_instance(FILE* fin, dataSet* dsptr);
int KP_greedy(dataSet* dsptr);
double KP_LP(dataSet* dsptr);
int KP_DP(dataSet* dsptr);
int KP_VP(dataSet* dsptr);