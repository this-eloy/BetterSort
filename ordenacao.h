#ifndef ORDENACAO_H
#define ORDENACAO_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    BUBBLE_SORT,
    INSERTION_SORT,
    INSERTION_BINARIO_SORT,
    SELECTION_SORT,
    SHELL_SORT,
    HEAP_SORT,
    QUICK_SORT,
    QUICK_ALEATORIO_SORT,
    MERGE_SORT
} Algoritmo;

typedef struct {
    uint64_t comparacoes;
    uint64_t movimentacoes;
} Metricas;

typedef struct {
    int *vetor;
    size_t tamanho;
    Metricas metricas;
} Ordenacao;

void ordenar_vetor(Ordenacao *dados, Algoritmo algoritmo);
void bubble_sort(Ordenacao *dados, int tamanho);
void insertion_sort(Ordenacao *dados, int tamanho);
void insertion_binario_sort(Ordenacao *dados, int tamanho);
void selection_sort(Ordenacao *dados, int tamanho);
void shell_sort(Ordenacao *dados, int tamanho);
void heap_sort(Ordenacao *dados, int tamanho);
void quick_sort(Ordenacao *dados, int tamanho);
void quick_aleatorio_sort(Ordenacao *dados, int tamanho);
void merge_sort(Ordenacao *dados, int tamanho);

#endif
