#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define V 8

void pesquisa_binaria(int vetor[V], int n) {
    int inicio=0, final=V-1;
    int atual=vetor[final/2];
    
    while(inicio <= final) {
        atual = (inicio + final)/2;
        
        if(n == vetor[atual]) {
            printf("Número '%d' encontrado na posição %d!", n, atual);
            return;
        } else if (n < vetor[atual]) {
            final = atual-1;
        } else {
            inicio = atual+1;
        }
    }
    
    printf("Número '%d' não encontrado!", n);
}

int main()
{
    int vetor[V]={4, 7, 13, 17, 26, 43, 61, 65};
    
    pesquisa_binaria(vetor, 26);
    
    
    return 0;
}