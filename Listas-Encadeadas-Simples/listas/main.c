#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define V 10

typedef struct Dado {
    int num;
    char nome[20];
} tdado;


void insere_inicio(tdado lista[], int *tam, char nome[]) {
    int i;
    tdado aux;
    
    if(*tam  < V) {
        for(i=*tam;i>0;i--) {
            aux = lista[i];
            lista[i+1] = aux;
            lista[i+1].num++;
        }
        
        lista[1].num = 1;
        strcpy(lista[1].nome, nome);
        (*tam)++;
    }
}

//ARRUMAR
void inverte_lista(tdado lista[], int *tam) {
    int i, j;
    tdado aux;
    
    for(i=*tam, j=0; i>1;i--,j--) {
        aux = lista[i];
        lista[i] = lista[i];
        lista[i+1].num++;
    }

}

void insere_ordenado(tdado lista[], int *tam, int pos, char nome[]) {
    int i;
    tdado aux;
    
    if(*tam  < V) {
        for(i=*tam;i>pos-1;i--) {
            aux = lista[i];
            lista[i+1] = aux;
            lista[i+1].num++;
        }
        
        lista[pos].num = pos;
        strcpy(lista[pos].nome, nome);
        (*tam)++;
    }
}

void insere(tdado lista[], int *tam, char nome[]) {
    if (*tam < V) {
        lista[*tam].num = *tam;
        strcpy(lista[*tam].nome, nome);
        (*tam)++;
    }
}

void print_lista(tdado lista[], int tam) {
    int i;
    for(i=1; i<tam;i++) {
        printf("Numero: %d\nNome: %s\n\n", lista[i].num, lista[i].nome);
    }
    printf("Tamanho da lista: %d", tam-1);
}

int main()
{
    int i, tam=1;
    
    tdado dados[V];
    
    insere(dados, &tam, "Augusto");
    insere(dados, &tam, "Fernando");
    
    insere_inicio(dados, &tam, "Suelen");
    insere_inicio(dados, &tam, "Rodrigo");
    
    insere_ordenado(dados, &tam, 3, "Felipe");
    
    //inverte_lista(dados, &tam);
    print_lista(dados, tam);
    
    
    return 0;
}
