#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define V 10

//PILHA C/ LISTA
typedef struct Lista_Dupla{
    int elemento;
    struct Lista_Dupla *prox;
} Lista_Dupla;

Lista_Dupla *pilha_lista=NULL;

//PILHA C/ VETOR
int vetor[V];
int index_v=-1;
    
//EMPILHAR PILHA C/ VETOR
void empilha_vetor(int elemento) {
    vetor[++index_v] = elemento;
    printf("Elemento empilhado: %d.\n", elemento);
}

//DESEMPILHAR PILHA C/ VETOR
int desempilha_vetor() {
    int saida;
    
    saida = vetor[index_v];
    vetor[index_v] = vetor[index_v+1];
    index_v--;
    
    printf("Elemento Desempilhado: %d.\n", saida);
    return saida;
}

//EMPILHAR PILHA C/ LISTA
void empilha_lista(int elemento) {
    Lista_Dupla *novo=(Lista_Dupla*)malloc(sizeof(Lista_Dupla));
    
    novo->elemento = elemento;
    novo->prox = pilha_lista;
    pilha_lista = novo;
    
    printf("Elemento Empilhado: %d.\n", elemento);
}

//DESEMPILHAR PILHA C/ LISTA
void desempilha_lista() {
    Lista_Dupla *aux = pilha_lista;
    pilha_lista = pilha_lista->prox;
    free(aux);
}

//PRINT PILHA VETOR
void print_pilha_vetor(int vetor[]) {
    printf("\n");
    for(int i=0; i<V;i++) {
        printf("%d ", vetor[i]);
    }
    printf("\n\n");
}

//PRINT PILHA LISTA
void print_pilha_lista(Lista_Dupla *topo) {
    printf("\n");
    while(topo != NULL) {
        printf("%d --> ", topo->elemento);
        topo = topo->prox;
        
        if(topo->prox==NULL) {
            printf("%d", topo->elemento);
            break;
        }
    }
    printf("\n\n");
}

int main()
{
    //empilha_vetor(1);
    //empilha_vetor(7);
    //empilha_vetor(5);
    //empilha_vetor(3);
    
    //print_pilha_vetor(vetor);
    
    //desempilha_vetor();
    //print_pilha_vetor(vetor);
    
    //desempilha_vetor();
    //print_pilha_vetor(vetor);
    
    empilha_lista(4);
    empilha_lista(2);
    empilha_lista(7);
    empilha_lista(12);
    empilha_lista(3);
    
    desempilha_lista();
    print_pilha_lista(pilha_lista);

    return 0;
}