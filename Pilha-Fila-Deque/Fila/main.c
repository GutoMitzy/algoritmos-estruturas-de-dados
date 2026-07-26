#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define V 5

typedef struct Lista {
    int elemento;
    struct Lista *prox;
} Lista;

//FILA LISTA
Lista *lista = NULL;
Lista *fim_l = NULL;

//FILA VETOR 
int fila[V];
int inicio_v = 0;
int fim_v = -1;

//ENFILEIRAR FILA VETOR
void enfileirar_vetor(int elemento) {
    if(++fim_v>=V) {
        fim_v = 0;
    }
    
    if(fila[fim_v]) {
        fim_v--;
        printf("Fila cheia! Considere desempilhar!");
        return;
    } else {
        fila[fim_v] = elemento;
    }
    
    printf("Elemento enfileirado: %d.\n", elemento);
}


//DESENFILEIRAR DA FILA VETOR
void desenfileirar_vetor() {
    fila[inicio_v++] = 0;
}

//ENFILEIRAR NA FILA LISTA
void enfileirar_lista(int elemento) {
    Lista *novo = (Lista*)malloc(sizeof(Lista));
    Lista *aux = lista;
    
    novo->elemento = elemento;
    novo->prox = NULL;
    
    if(aux==NULL) {
        lista = novo;
        fim_l = novo;
    } else {
        hile((aux->prox)!=NULL) {
          w  aux = aux->prox;
        }
        
        aux->prox = novo;
        fim_l = novo;
    }
}

//DESENFILEIRAR DA FILA LISTA
void desenfileirar_lista() {
    if(lista==NULL) return;
    
    Lista *aux = lista;
    lista = lista->prox;
    
    free(aux);
}

//PRINT VETOR
void print_fila_vetor(int vetor[]) {
    int i;
    printf("\nFILA: ");
    
    for(i=inicio_v;i<V;i++) {
        printf("%d ", vetor[i]);
    }
    
    if(i!=fim_v) {
        for(i=0;i<=fim_v;i++) {
            printf("%d ", vetor[i]);
        }
    }
    
    printf("\n\n");
}

//PRINT LISTA
void print_fila_lista(Lista *lista) {
    while(lista!=NULL) {
        printf("%d ", lista->elemento);
        lista = lista->prox;
    }
}

int main()
{
    /*
    enfileirar_vetor(3);
    enfileirar_vetor(6);
    enfileirar_vetor(2);
    enfileirar_vetor(1);
    enfileirar_vetor(8);
    desenfileirar_vetor();
    enfileirar_vetor(4);
    enfileirar_vetor(7);
    */
    
    
    enfileirar_lista(1);
    enfileirar_lista(5);
    enfileirar_lista(12);
    enfileirar_lista(4);
    
    desenfileirar_lista();
    desenfileirar_lista();
    
    
    
    print_fila_lista(lista);
    //print_fila_vetor(fila);

    return 0;
}