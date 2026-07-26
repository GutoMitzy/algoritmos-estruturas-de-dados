#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define V 50

//QUICKSORT
int particao(int vetor[], int low, int high) {
    int pivo = vetor[high];
    int i = low - 1, j, aux;
    
    for(j=low;j<high;j++) {
        if(vetor[j]<=pivo) {
            i++;
            aux = vetor[i];
            vetor[i] = vetor[j];
            vetor[j] = aux;
        }
    }
    
    aux = vetor[i+1];
    vetor[i+1] = vetor[high];
    vetor[high] = aux;
    return i + 1;
}

void quick_sort(int vetor[], int low, int high) {
    if(low<high) {
        int pi = particao(vetor, low, high);
        
        quick_sort(vetor, low, pi-1);
        quick_sort(vetor, pi+1, high);
    }
}

//SHELLSORT

//MERGESORT

//RADIXSORT

//HEAPSORT

void mostra_vetor(int vetor[]) {
    int i;
    for (i=0;i<50;i++) {
        printf("%d ", vetor[i]);
    }
}

int main()
{
    int vetor[V] = {
        42, 7, 89, 15, 63, 28, 91, 3, 74, 56,
        12, 99, 34, 67, 1, 45, 82, 23, 76, 54,
        31, 18, 97, 6, 71, 39, 84, 20, 58, 11,
        95, 47, 26, 80, 14, 61, 36, 88, 5, 73,
        50, 29, 92, 9, 65, 41, 78, 17, 53, 100
    };

    quick_sort(vetor, vetor[0], vetor[V]);
    mostra_vetor(vetor);

    return 0;
}