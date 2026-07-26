#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct dado {
    int num;
    struct dado *prox;
    struct dado *ant;
} Elemento;

//Print básico
void print_lista(Elemento *dado) {
    while(dado != NULL) {
        printf("%d ", (*dado).num);
        dado = (*dado).prox;
    }
    printf("\n\n");
}

//Print lista invertida
void print_lista_invertido(Elemento *dado) {
    while((*dado).prox != NULL) {
        dado = (*dado).prox;
    }
    
    while(dado != NULL) {
        printf("%d ", (*dado).num);
        dado = (*dado).ant;
    }
    printf("\n\n");
}

//Insere no final da lista
void insere_lista(Elemento **dado, int n) {
    Elemento *novo = (Elemento*)malloc(sizeof(Elemento));
    Elemento *aux = *dado;
    
    if(novo == NULL) {
        printf("Erro de alocação dinâmica!"); 
        exit(0);
    }
    
    (*novo).num = n;
    (*novo).prox = NULL;
    (*novo).ant = NULL;
    
    if(*dado == NULL) {
        *dado = novo;
    } else {
        while((*aux).prox != NULL ) {
            aux = (*aux).prox;
        }
        
        (*novo).ant = aux;
        (*aux).prox = novo;
    }
    
}

//Print Recursivo - Pilha
void print_lista_recursivo(Elemento *dado) {
    //Caso queiramos que seja inverso, basta colocar o 'printf' depois da chamada recursiva!
    if(dado != NULL) {
        printf("%d ", (*dado).num);
        print_lista_recursivo((*dado).prox);
    }
}

//Insere no início da lista
void insere_inicio(Elemento **dado, int n) {
    Elemento *novo = (Elemento*)malloc(sizeof(Elemento));
    
    if(novo == NULL) {
        printf("Erro de alocação dinâmica!"); 
        exit(0);
    }
    
    (*novo).num = n;
    (*novo).prox = *dado;
    (*(*dado)).ant = novo;
    *dado = novo;
}

//Adiciona elemento em ordem numérica
void insere_ordenado(Elemento **dado, int n) {
    Elemento *novo = (Elemento*)malloc(sizeof(Elemento));
    Elemento *aux = *dado;
    
    if(novo == NULL) {
        printf("Erro de alocação dinâmica!"); 
        exit(0);
    }
    
    (*novo).num = n;
    
    if (*dado == NULL || (*(*dado)).num >= n) {
        (*novo).prox = *dado;
        (*aux).ant = novo;
        *dado = novo;
    } else {
        while(aux != NULL && (*aux).num < n) {
            aux = (*aux).prox;
        }
        
        (*novo).prox = aux;
        (*novo).ant = (*aux).ant;
        (*(*aux).ant).prox = novo;
        (*aux).ant = novo;
        
    }
}

//Remove o último elemento da lista
void remove_ultimo(Elemento **dado) {
    Elemento *aux = *dado;
    
    while((*aux).prox != NULL) {
        aux = (*aux).prox;
    }
    
    (*(*aux).ant).prox = NULL;
    free(aux);
}

//Remove um valor especificado da lista
void remove_valor(Elemento **dado, int v) {
    Elemento *aux = *dado;
    
    while(aux != NULL && (*aux).num != v) {
        aux = aux->prox;
    }
    
    
    (aux->ant)->prox = aux->prox;
    (aux->prox)->ant = aux->ant;
    free(aux);
}

//Remove o primeiro Elemento
void remove_inicio(Elemento **dado) {
    Elemento *aux = *dado;
    
    *dado = (*dado)->prox;
    (aux->prox)->ant = NULL;
    free(aux);
}

int main()
{
    Elemento *lista = NULL, *lista2 = NULL, *lista3 = NULL;
    
    insere_lista(&lista, 2);
    insere_lista(&lista, 4);
    insere_lista(&lista, 6);
    
    insere_inicio(&lista, 1);
    insere_inicio(&lista, 0);
    
    insere_ordenado(&lista, 3);
    insere_ordenado(&lista, 5);
    
    remove_ultimo(&lista);
    remove_valor(&lista, 2);
    remove_inicio(&lista);
    remove_inicio(&lista);
    
    //print_lista(lista);
    //print_lista_invertido(lista);
    print_lista_recursivo(lista);
    
    free(lista);
    free(lista2);
    free(lista3);
    return 0;
}