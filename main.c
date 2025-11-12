#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>
#include "ord.h"

//Função para medir tempo de execução de um algoritmo de ordenação
void MedirTempoOrdenacao(void (*sortFunc)(int[], int), int num[], int n, const char *nomeAlgoritmo) {

    clock_t inicio = clock();
    sortFunc(num, n);
    clock_t fim = clock();
    double tempo_gasto = (double)(fim - inicio) / CLOCKS_PER_SEC;
    printf("\nO tempo gasto para o %s ordenar os números foi de: %f segundos\n", nomeAlgoritmo, tempo_gasto);

}

//Função para restaurar os números originais
void RestaurarNumeros(int num[], int backup[], int n) {

    int i;

    for (i = 0; i < n; i++) {

        num[i] = backup[i];

    }
}

//Função principal de ordenação
void Ordenar(int n, int num100[], int numcresc[], int numdesc[], int backup[], int n_ord) {

    printf("\nTempo de ordenação crescente:\n");
    
    MedirTempoOrdenacao(Insertionsort, numcresc, n, "Insertionsort");

    MedirTempoOrdenacao(Selectionsort, numcresc, n, "Selectionsort");

    MedirTempoOrdenacao(Bubblesort, numcresc, n, "Bubblesort");

    printf("\nTempo de ordenação decrescente:\n");

    MedirTempoOrdenacao(Insertionsort, numdesc, n, "Insertionsort");

    MedirTempoOrdenacao(Selectionsort, numdesc, n, "Selectionsort");

    MedirTempoOrdenacao(Bubblesort, numdesc, n, "Bubblesort");

    printf("\nTempo de ordenação aleatório:\n");

    RestaurarNumeros(num100, backup, n);
    MedirTempoOrdenacao(Insertionsort, num100, n, "Insertionsort");
    
    RestaurarNumeros(num100, backup, n);
    MedirTempoOrdenacao(Selectionsort, num100, n, "Selectionsort");

    RestaurarNumeros(num100, backup, n);
    MedirTempoOrdenacao(Bubblesort, num100, n, "Bubblesort");

}

//Parte principal do código
int main() {

    setlocale(LC_ALL, "portuguese");
    srand(time(NULL));

    int n, i, j, aleatorio, valida_n = 0;
    char ord;

    printf("As opções de números possíveis são de 100, 1000, 10000, 100000 e 1000000, insira um desses valores: ");
    scanf("%d", &n);

    int *num100 = (int*)malloc(n * sizeof(int));
    int *numcresc = (int*)malloc(n * sizeof(int));
    int *numdesc = (int*)malloc(n * sizeof(int));
    int *backup_n100 = (int*)malloc(n * sizeof(int));

    if (num100 == NULL || backup_n100 == NULL || numcresc == NULL || numdesc == NULL){

        printf("Erro crítico: Falha ao alocar memória para %d elementos.\n", n);
        return 1;

    }

    printf("Gerando números aleatórios...\n");
    clock_t inicio = clock();

    for(i=0; i<n; i++){

        numcresc[i] = i;
        numdesc[i] = n-i;

    }

    for (i = 0; i < n; i++) {

        aleatorio = rand() % n + 1;
        num100[i] = aleatorio;
        backup_n100[i] = aleatorio;

    }

    clock_t fim = clock();
    double tempo_gasto = (double)(fim - inicio) / CLOCKS_PER_SEC;
    printf("O tempo gasto para gerar os números foi de: %f segundos\n", tempo_gasto);

    printf("\n--------------------------------------------------------\n");
    printf("-------Sistema de Ordenação de Números Aleatórios-------\n");
    printf("-O sistema ordenará com cada algoritmo individualmente-");

    Ordenar(n, num100, numcresc, numdesc, backup_n100, ord);

    free(num100);
    free(backup_n100);

    return 0;

}
