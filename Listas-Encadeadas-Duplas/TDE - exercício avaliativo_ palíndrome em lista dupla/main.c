#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct dado {
    char letra;
    struct dado *prox;
    struct dado *ant;
} Elemento;

//Print básico
void print_lista(Elemento *dado) {
    printf("Palava armazenada:\n");
    while(dado != NULL) {
        printf("%c", (*dado).letra);
        dado = (*dado).prox;
    }
    printf("\n\n");
}

//Insere no final da lista
void insere_lista(Elemento **dado, char c) {
    Elemento *novo = (Elemento*)malloc(sizeof(Elemento));
    Elemento *aux = *dado;
    
    if(novo == NULL) {
        printf("Erro de alocação dinâmica!"); 
        exit(0);
    }
    
    (*novo).letra = c;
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

void verifica_palindromo(Elemento **dado) {
    int palindromo = 1;
    Elemento *inicio = *dado, *fim = *dado;
    
    while(fim->prox != NULL) {
        fim = fim->prox;
    }
    
    while(inicio != fim && inicio->ant != fim) {
        if(inicio->letra != fim->letra) {
            palindromo = 0;
        }
        
        inicio = inicio->prox;
        fim = fim->ant;
    }
    
    palindromo == 1 ? printf("A lista contém um Palídromo!") : printf("A lista não contém um Palídromo!");
}

void libera_lista(Elemento *dado) {
    Elemento *aux;
    while (dado != NULL) {
        aux = dado;
        dado = dado->prox;
        free(aux);
    }
}


int main()
{
    Elemento *lista = NULL;
    
    insere_lista(&lista, 'a');
    insere_lista(&lista, 'r');
    insere_lista(&lista, 'a');
    insere_lista(&lista, 'r');
    insere_lista(&lista, 'a');

    print_lista(lista);
    verifica_palindromo(&lista);
    libera_lista(lista);
    
    return 0;
}