#include "ordenacao.h"
#include <stdlib.h>

static void trocar(int *a, int *b, Metricas *metricas);
static void heapify(Ordenacao *dados, int tamanho, int raiz);
static int particionar_lomuto(Ordenacao *dados, int inicio, int fim);
static void quick_sort_recursivo(Ordenacao *dados, int inicio, int fim);
static void intercalar(Ordenacao *dados, int *aux, int inicio, int meio, int fim);
static void merge_sort_recursivo(Ordenacao *dados, int *aux, int inicio, int fim);

static void trocar(int *a, int *b, Metricas *metricas) {
    int temp = *a;
    *a = *b;
    *b = temp;
    metricas->movimentacoes++;
}

void bubble_sort(Ordenacao *dados, int tamanho) {
    int i, j, trocou;
    for (i = 0; i < tamanho - 1; i++) {
        trocou = 0;
        for (j = 0; j < tamanho - i - 1; j++) {
            dados->metricas.comparacoes++;
            if (dados->vetor[j] > dados->vetor[j + 1]) {
                trocar(&dados->vetor[j], &dados->vetor[j + 1], &dados->metricas);
                trocou = 1;
            }
        }
        if (!trocou) {
            break;
        }
    }
}

void insertion_sort(Ordenacao *dados, int tamanho) {
    int i, j, chave;
    for (i = 1; i < tamanho; i++) {
        chave = dados->vetor[i];
        j = i - 1;
        while (j >= 0) {
            dados->metricas.comparacoes++;
            if (dados->vetor[j] > chave) {
                dados->vetor[j + 1] = dados->vetor[j];
                dados->metricas.movimentacoes++;
                j--;
            } else {
                break;
            }
        }
        if (j + 1 != i) {
            dados->vetor[j + 1] = chave;
            dados->metricas.movimentacoes++;
        }
    }
}

void insertion_binario_sort(Ordenacao *dados, int tamanho) {

    int i, j, chave, esq, dir, meio;

    for (i = 1; i < tamanho; i++){
        chave = dados->vetor[i];
        esq = 0;
        dir = i;

        while (esq < dir){
            meio = esq + (dir - esq) / 2;
            dados->metricas.comparacoes++;

            if (dados->vetor[meio] > chave){
                dir = meio;
            } else {
                esq = meio + 1;
            }
        }
        
        if (esq != i){
            for (j = i; j > esq; j--){
                dados->vetor[j] = dados->vetor[j - 1];
                dados->metricas.movimentacoes++;
            }

            dados->vetor[esq] = chave;
            dados->metricas.movimentacoes++;
        }
    }
}


void selection_sort(Ordenacao *dados, int tamanho) {
    int i, j, min_idx;
    for (i = 0; i < tamanho - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < tamanho; j++) {
            dados->metricas.comparacoes++;
            if (dados->vetor[j] < dados->vetor[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            trocar(&dados->vetor[i], &dados->vetor[min_idx], &dados->metricas);
        }
    }
}

void shell_sort(Ordenacao *dados, int tamanho) {
    int gap, i, j, temp;
    for (gap = tamanho / 2; gap > 0; gap /= 2) {
        for (i = gap; i < tamanho; i++) {
            temp = dados->vetor[i];
            j = i;
            while (j >= gap) {
                dados->metricas.comparacoes++;
                if (dados->vetor[j - gap] > temp) {
                    dados->vetor[j] = dados->vetor[j - gap];
                    dados->metricas.movimentacoes++;
                    j -= gap;
                } else {
                    break;
                }
            }
            if (j != i) {
                dados->vetor[j] = temp;
                dados->metricas.movimentacoes++;
            }
        }
    }
}

static void heapify(Ordenacao *dados, int tamanho, int raiz) {
    int maior = raiz;
    int esquerda = 2 * raiz + 1;
    int direita = 2 * raiz + 2;

    if (esquerda < tamanho) {
        dados->metricas.comparacoes++;
        if (dados->vetor[esquerda] > dados->vetor[maior]) {
            maior = esquerda;
        }
    }

    if (direita < tamanho) {
        dados->metricas.comparacoes++;
        if (dados->vetor[direita] > dados->vetor[maior]) {
            maior = direita;
        }
    }

    if (maior != raiz) {
        trocar(&dados->vetor[raiz], &dados->vetor[maior], &dados->metricas);
        heapify(dados, tamanho, maior);
    }
}

void heap_sort(Ordenacao *dados, int tamanho) {
    int i;
    for (i = tamanho / 2 - 1; i >= 0; i--) {
        heapify(dados, tamanho, i);
    }
    for (i = tamanho - 1; i > 0; i--) {
        trocar(&dados->vetor[0], &dados->vetor[i], &dados->metricas);
        heapify(dados, i, 0);
    }
}

static int particionar_lomuto(Ordenacao *dados, int inicio, int fim) {
    int pivo = dados->vetor[fim];
    int i = inicio - 1;
    int j;

    for (j = inicio; j < fim; j++) {
        dados->metricas.comparacoes++;
        if (dados->vetor[j] <= pivo) {
            i++;
            if (i != j) {
                trocar(&dados->vetor[i], &dados->vetor[j], &dados->metricas);
            }
        }
    }

    if (i + 1 != fim) {
        trocar(&dados->vetor[i + 1], &dados->vetor[fim], &dados->metricas);
    }

    return i + 1;
}

static void quick_sort_recursivo(Ordenacao *dados, int inicio, int fim) {
    if (inicio < fim) {
        int p = particionar_lomuto(dados, inicio, fim);
        quick_sort_recursivo(dados, inicio, p - 1);
        quick_sort_recursivo(dados, p + 1, fim);
    }
}

void quick_sort(Ordenacao *dados, int tamanho) {
    if (tamanho > 1) {
        quick_sort_recursivo(dados, 0, tamanho - 1);
    }
}

// gerador aleatorio (pivo aleatorio)

static uint32_t estado_aleatorio = 2463534242u;

static uint32_t proximo_aleatorio(void) {
    estado_aleatorio ^= estado_aleatorio << 13;
    estado_aleatorio ^= estado_aleatorio >> 17;
    estado_aleatorio ^= estado_aleatorio << 5;
    return estado_aleatorio;
}

static int particionar_aleatorio(Ordenacao *dados, int inicio, int fim){

    int tam = fim - inicio + 1;
    int idx = inicio + (int)(proximo_aleatorio() % (uint32_t)tam);
    
    if(idx != fim){
        trocar(&dados->vetor[idx], &dados->vetor[fim], &dados->metricas);
    }
    return particionar_lomuto(dados, inicio, fim);
}

static void quick_aleatorio_recursivo(Ordenacao *dados, int inicio, int fim){
    if (inicio < fim){
        int p = particionar_aleatorio(dados, inicio, fim);
        quick_aleatorio_recursivo(dados, inicio, p - 1);
        quick_aleatorio_recursivo(dados, p + 1, fim);
    }
    
}

void quick_aleatorio_sort(Ordenacao *dados, int tamanho){

    estado_aleatorio = 2463534242u;

    if (tamanho > 1){
        quick_aleatorio_recursivo(dados, 0, tamanho - 1);
    }
    
}


static void intercalar(Ordenacao *dados, int *aux, int inicio, int meio, int fim) {
    int k, i, j;
    for (k = inicio; k <= fim; k++) {
        aux[k] = dados->vetor[k];
    }

    i = inicio;
    j = meio + 1;

    for (k = inicio; k <= fim; k++) {
        if (i > meio) {
            dados->vetor[k] = aux[j++];
            dados->metricas.movimentacoes++;
        } else if (j > fim) {
            dados->vetor[k] = aux[i++];
            dados->metricas.movimentacoes++;
        } else {
            dados->metricas.comparacoes++;
            if (aux[i] <= aux[j]) {
                dados->vetor[k] = aux[i++];
                dados->metricas.movimentacoes++;
            } else {
                dados->vetor[k] = aux[j++];
                dados->metricas.movimentacoes++;
            }
        }
    }
}

static void merge_sort_recursivo(Ordenacao *dados, int *aux, int inicio, int fim) {
    if (inicio < fim) {
        int meio = inicio + (fim - inicio) / 2;
        merge_sort_recursivo(dados, aux, inicio, meio);
        merge_sort_recursivo(dados, aux, meio + 1, fim);
        intercalar(dados, aux, inicio, meio, fim);
    }
}

void merge_sort(Ordenacao *dados, int tamanho) {
    int *aux;
    if (tamanho <= 1) {
        return;
    }
    aux = (int *)malloc((size_t)tamanho * sizeof(int));
    if (!aux) {
        return;
    }
    merge_sort_recursivo(dados, aux, 0, tamanho - 1);
    free(aux);
}

void ordenar_vetor(Ordenacao *dados, Algoritmo algoritmo) {
    dados->metricas = (Metricas){0};
    switch (algoritmo) {
        case BUBBLE_SORT:
            bubble_sort(dados, (int)dados->tamanho);
            break;
        case INSERTION_SORT:
            insertion_sort(dados, (int)dados->tamanho);
            break;
        case INSERTION_BINARIO_SORT:
                insertion_binario_sort(dados, (int)dados->tamanho);
            break;
        case SELECTION_SORT:
            selection_sort(dados, (int)dados->tamanho);
            break;
        case SHELL_SORT:
            shell_sort(dados, (int)dados->tamanho);
            break;
        case HEAP_SORT:
            heap_sort(dados, (int)dados->tamanho);
            break;
        case QUICK_SORT:
            quick_sort(dados, (int)dados->tamanho);
            break;
        case QUICK_ALEATORIO_SORT:
            quick_aleatorio_sort(dados, (int)dados->tamanho);
            break;
        case MERGE_SORT:
            merge_sort(dados, (int)dados->tamanho);
            break;
    }
}
