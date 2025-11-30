#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "sort.h"

/* Bubble sort por nome (alfabetico) */
void bubbleSortNome(Item arr[], int n, long *comparacoes) {
    if (comparacoes) *comparacoes = 0;
    for (int i=0;i<n-1;i++){
        for (int j=0;j<n-1-i;j++){
            if (comparacoes) (*comparacoes)++;
            if (strcmp(arr[j].nome, arr[j+1].nome) > 0) {
                Item tmp = arr[j]; arr[j] = arr[j+1]; arr[j+1]=tmp;
            }
        }
    }
}

/* Insertion sort por tipo (alfabetico) */
void insertionSortTipo(Item arr[], int n, long *comparacoes) {
    if (comparacoes) *comparacoes = 0;
    for (int i=1;i<n;i++){
        Item key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            if (comparacoes) (*comparacoes)++;
            if (strcmp(arr[j].tipo, key.tipo) > 0) {
                arr[j+1] = arr[j];
                j--;
            } else break;
        }
        arr[j+1] = key;
    }
}

/* Selection sort por prioridade (maior prioridade primeiro) */
void selectionSortPrioridade(Item arr[], int n, long *comparacoes) {
    if (comparacoes) *comparacoes = 0;
    for (int i=0;i<n-1;i++){
        int best = i;
        for (int j=i+1;j<n;j++){
            if (comparacoes) (*comparacoes)++;
            if (arr[j].prioridade > arr[best].prioridade) best = j;
        }
        if (best != i) {
            Item tmp = arr[i]; arr[i]=arr[best]; arr[best]=tmp;
        }
    }
}

/* Binary search by name - assumes array is sorted by name ascending.
   comparisons counter increments for each strcmp call.
*/
int buscaBinariaPorNome(Item arr[], int n, const char key[], long *comparacoes) {
    int lo = 0, hi = n - 1;
    if (comparacoes) *comparacoes = 0;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (comparacoes) (*comparacoes)++;
        int cmp = strcmp(arr[mid].nome, key);
        if (cmp == 0) return mid;
        if (cmp < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

void mostrarComponentes(Item arr[], int n) {
    printf("\nComponentes (%d):\n", n);
    printf("%-3s %-30s %-20s %-10s %-10s\n","N","NOME","TIPO","PRIOR.","QUANT.");
    for (int i=0;i<n;i++){
        printf("%-3d %-30s %-20s %-10d %-10d\n", i+1, arr[i].nome, arr[i].tipo, arr[i].prioridade, arr[i].quantidade);
    }
}
