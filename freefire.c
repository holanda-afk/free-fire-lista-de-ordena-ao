#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20

typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;

// Funções de ordenação
void bubble_sort(Componente componentes[], int n, int *comparacoes) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            (*comparacoes)++;
            if (strcmp(componentes[j].nome, componentes[j + 1].nome) > 0) {
                Componente temp = componentes[j];
                componentes[j] = componentes[j + 1];
                componentes[j + 1] = temp;
            }
        }
    }
}

void insertion_sort(Componente componentes[], int n, int *comparacoes) {
    for (int i = 1; i < n; i++) {
        Componente key = componentes[i];
        int j = i - 1;
        while (j >= 0 && strcmp(componentes[j].tipo, key.tipo) > 0) {
            (*comparacoes)++;
            componentes[j + 1] = componentes[j];
            j--;
        }
        componentes[j + 1] = key;
    }
}

void selection_sort(Componente componentes[], int n, int *comparacoes) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            (*comparacoes)++;
            if (componentes[j].prioridade < componentes[min_idx].prioridade) {
                min_idx = j;
            }
        }
        Componente temp = componentes[min_idx];
        componentes[min_idx] = componentes[i];
        componentes[i] = temp;
    }
}


// Função de busca binária
int busca_binaria(Componente componentes[], int n, const char* chave) {
    int esquerda = 0, direita = n - 1;
    while (esquerda <= direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        int comparacao = strcmp(componentes[meio].nome, chave);
        if (comparacao == 0) return meio;
        else if (comparacao < 0) esquerda = meio + 1;
        else direita = meio - 1;
    }
    return -1;
}

void cadastrar_componentes(Componente componentes[], int *n) {
    for (int i = 0; i < MAX_COMPONENTES; i++) {
        printf("Cadastro do componente %d:\n", i + 1);
        printf("Nome: ");
        scanf("%s", componentes[i].nome);
        printf("Tipo: ");
        scanf("%s", componentes[i].tipo);
        printf("Prioridade (1-10): ");
        scanf("%d", &componentes[i].prioridade);
        (*n)++;
        
        if (*n >= MAX_COMPONENTES) break;
    }
}

void exibir_componentes(Componente componentes[], int n) {
    printf("\nComponentes cadastrados:\n");
    for (int i = 0; i < n; i++) {
        printf("Nome: %s, Tipo: %s, Prioridade: %d\n", componentes[i].nome, componentes[i].tipo, componentes[i].prioridade);
    }
}

int main() {
    Componente componentes[MAX_COMPONENTES];
    int n = 0, comparacoes;
    char chave[30];

    // Cadastro dos componentes
    cadastrar_componentes(componentes, &n);
    exibir_componentes(componentes, n);

    // Opções de ordenação
    printf("\nEscolha o critério de ordenação:\n");
    printf("1. Bubble Sort (nome)\n");
    printf("2. Insertion Sort (tipo)\n");
    printf("3. Selection Sort (prioridade)\n");
    int escolha;
    scanf("%d", &escolha);

    clock_t inicio, fim;

    switch (escolha) {
        case 1:
            comparacoes = 0;
            inicio = clock();
            bubble_sort(componentes, n, &comparacoes);
            fim = clock();
            printf("Bubble Sort - Comparações: %d, Tempo: %.2f segundos\n", comparacoes, (double)(fim - inicio) / CLOCKS_PER_SEC);
            break;
        case 2:
            comparacoes = 0;
            inicio = clock();
            insertion_sort(component

