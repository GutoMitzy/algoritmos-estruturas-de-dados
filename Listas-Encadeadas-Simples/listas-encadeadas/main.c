#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct dado {
    int num;
    struct dado *prox;
} Elemento;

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
    
    if(*dado == NULL) {
        *dado = novo;
    } else {
        while((*aux).prox != NULL ) {
            aux = (*aux).prox;
        }
        
        (*aux).prox = novo;
    }
    
}

//Print básico
void print_lista(Elemento *dado) {
    
    while(dado != NULL) {
        printf("%d ", (*dado).num);
        dado = (*dado).prox;
    }
    printf("\n\n");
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
        *dado = novo;
    } else {
        while((*aux).prox != NULL && (*(*aux).prox).num < n) {
            aux = (*aux).prox;
        }
        
        (*novo).prox = (*aux).prox;
        (*aux).prox = novo;
    }
}

//Aponta se a lista está em ordem crescente/decrescente
void verifica_ordenacao(Elemento **dado) {
    Elemento *aux = *dado;
    int ordenado = 1, crescente = 1, decrescente = 1;
    
    while ((*aux).prox != NULL) {
        if ((*aux).num > (*(*aux).prox).num) {
            crescente = 0;
        }
        if ((*aux).num < (*(*aux).prox).num) {
            decrescente = 0;
        }
        
        aux = (*aux).prox;
    }
    
    if(crescente || decrescente) {
        printf("Lista ordenada!\n");
    } else {
        printf("Lista não ordenada!\n");
    }
}

//Escreve a lista em outra
void copia_lista(Elemento **dado, Elemento **copia) {
    Elemento *aux = *dado;
    Elemento *ultima_copia = NULL;
    
    if (aux != NULL) {
        while(aux != NULL) {
            Elemento *nova_copia = (Elemento*)malloc(sizeof(Elemento));
            
            if(nova_copia == NULL) {
                printf("Erro de alocação dinâmica!"); 
                exit(0);
            }
            
            (*nova_copia).num = (*aux).num;
            (*nova_copia).prox = NULL; 
            
            if (*copia != NULL) {
                (*ultima_copia).prox = nova_copia;
                ultima_copia = nova_copia;
            } else {
                *copia = nova_copia;
                ultima_copia = nova_copia;
            }
            
            aux = (*aux).prox;
        }
    } else {
        printf("Lista vazia!");
    }
}

//Inverte a lista sem colocar em uma nova
void inverte_lista(Elemento **dado) {
   Elemento *atual = *dado, *ultima_copia=NULL;
   int i;
   
   if(atual == NULL) {
        printf("Lista vazia!");
        return;
    }
    
    while(atual != NULL) {
        Elemento *nova_copia = (Elemento*)malloc(sizeof(Elemento));
        
        (*nova_copia).num = (*atual).num;
        (*nova_copia).prox = ultima_copia;
        
        ultima_copia = nova_copia;
        atual = (*atual).prox;
        *dado = nova_copia;
    }
}

//Inverte a lista e coloca em outra
void inverte_copia_lista(Elemento **dado, Elemento **copia) {
    Elemento *atual = *dado;
    Elemento *ultima_copia = NULL;
    
    if(atual == NULL) {
        printf("Lista vazia!");
        return;
    }
    
    while(atual != NULL) {
        Elemento *nova_copia = (Elemento*)malloc(sizeof(Elemento));
        
        (*nova_copia).num = (*atual).num;
        (*nova_copia).prox = ultima_copia;
        
        *copia = nova_copia;
        ultima_copia = nova_copia;
        
        atual = (*atual).prox;
    }
}

void concatena_listas(int **vet, int **vet2) {
    
}

void cont_ocorrencia() {
    
}

void exibe_repetidos() {
    
}

void soma_impares() {
    
}



int main()
{
    Elemento *lista = NULL, *lista2 = NULL, *lista3 = NULL;
    
    insere_lista(&lista, 2);
    insere_lista(&lista, 4);
    insere_lista(&lista, 5);
    
    insere_inicio(&lista, 1);
    insere_ordenado(&lista, 3);
    
    //verifica_ordenacao(&lista);
    
    //copia_lista(&lista, &lista2);
    //inverte_copia_lista(&lista, &lista2);
    inverte_lista(&lista);
    
    //print_lista(lista);
    print_lista_recursivo(lista);
    
    free(lista);
    free(lista2);
    free(lista3);
    return 0;
}