#ifndef SORT_H
#define SORT_H

#include "item.h"

/* Sorting algorithms signatures */
void bubbleSortNome(Item arr[], int n, long *comparacoes);
void insertionSortTipo(Item arr[], int n, long *comparacoes);
void selectionSortPrioridade(Item arr[], int n, long *comparacoes);

/* Binary search by name (assumes array sorted by name) */
int buscaBinariaPorNome(Item arr[], int n, const char key[] , long *comparacoes);

/* Utility */
void mostrarComponentes(Item arr[], int n);

#endif /* SORT_H */
