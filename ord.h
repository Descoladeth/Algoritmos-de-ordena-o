#include <stdbool.h>

#ifndef ORD_H
#define ORD_H

//Cria uma função para ordenação dos dados utilizando de Bubblesort
void Bubblesort(int num[], int b) {
    
    // Percorre todos os elementos do array
    for (int i = 0; i < b - 1; i++) {
        
        // Flag para otimização
        bool trocado = false;
        
        // Últimos i elementos já estão ordenados
        for (int j = 0; j < b - i - 1; j++) {
            
            // Troca se elemento atual > próximo
            if (num[j] > num[j + 1]) {
                
                // Troca os elementos
                int temp = num[j];
                num[j] = num[j + 1];
                num[j + 1] = temp;
                trocado = true;
                
            }
        }
        
        // Se não houve troca, array está ordenado
        if (trocado != true) break;
        
    }
}

void Selectionsort(int num[], int n) {
    
    // Percorre todo o array
    for (int i = 0; i < n - 1; i++) {
        
        // Encontra o índice do menor elemento
        int minIdx = i;
        
        for (int j = i + 1; j < n; j++) {
            
            if (num[j] < num[minIdx]) {
                
                minIdx = j;
                
            }
        }
        
        // Troca o menor elemento com o primeiro não ordenado
        int temp = num[minIdx];
        num[minIdx] = num[i];
        num[i] = temp;
        
    }
}

void Insertionsort(int num[], int b) {
    
    // Percorre do segundo elemento até o final
    for (int i = 1; i < b; i++) {
        
        int key = num[i];  // Elemento a ser inserido
        int j = i - 1;      // Índice do último elemento ordenado
        
        // Move elementos maiores que key uma posição à frente
        while (j >= 0 && num[j] > key) {
            
            num[j + 1] = num[j];
            j--;
            
        }
        
        // Insere key na posição correta
        num[j + 1] = key;
        
    }
}

#endif