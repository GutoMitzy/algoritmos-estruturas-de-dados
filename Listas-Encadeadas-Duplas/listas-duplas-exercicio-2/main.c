#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Elemento {
    char nome[15];
    float nota;
    struct Elemento *prox, *ant;
} Elemento;

void print_lista(Elemento *dado) {
    int i;
    while(dado!=NULL) {
        printf("Nome: %s\nNota: %f\n\n", dado->nome, dado->nota);
        dado = dado->prox;
    }
}

void insere_ordenado(Elemento **dado, char nome[], float nota) {
    Elemento *aux = *dado;
    Elemento *novo = (Elemento*)malloc(sizeof(Elemento));
    
    strcpy(novo->nome, nome); 
    novo->nota = nota;
    
    if(aux == NULL || aux->nota >= nota) {
        novo->prox = *dado;
        aux->ant = novo;
        *dado = novo;
    } else {
        while(aux != NULL && aux->nota < nota) {
            aux = aux->prox;
        }
        (aux->ant)->prox = novo;
        novo->ant = aux->ant;
        aux->ant = novo;
        novo->prox = aux;
    }
}

int main() {
    Elemento *lista=NULL;
    
    insere_ordenado(&lista, "Augusto", 8.8);
    insere_ordenado(&lista, "Suelen", 9.1);
    insere_ordenado(&lista, "Fernando", 7.4);
    insere_ordenado(&lista, "Francisco", 8.2);
    
    print_lista(lista);
    return 0;
}