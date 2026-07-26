#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Pessoa {
    char nome[20];
    struct Pessoa *prox;
} Pessoa;

//Insere ordem alfabética - pode nomes repetidos
void insere_ordenado(Pessoa **lista, char nome[]) {
    Pessoa *novo = (Pessoa*)malloc(sizeof(Pessoa));
    Pessoa *atual = *lista;
    
    if (novo == NULL) {
        printf("Erro de alocação dinâmica!"); 
        exit(0);
    }
    
    strcpy((*novo).nome, nome);
    (*novo).prox = NULL;
    
    if(*lista == NULL || strcmp(nome, (**lista).nome) < 0) {
        (*novo).prox = *lista;
        *lista = novo;
        
    } else {
        while((*atual).prox != NULL && strcmp((*(*atual).prox).nome, nome) < 0) {
            atual = (*atual).prox;
        }
        
        (*novo).prox = (*atual).prox;
        (*atual).prox = novo;
    }
}

//por valor (caso tenha repetido, remover todos)
void remover_nome(Pessoa **lista, char nome[]) {
    Pessoa *aux;
    Pessoa *remover;
    int encontrou = 0;
    
    if (*lista == NULL) {
        printf("Lista vazia.\n");
        return;
    }

    while (*lista != NULL && strcmp((**lista).nome, nome) == 0) {
        remover = *lista;
        *lista = (**lista).prox;
        free(remover);
        encontrou = 1;
    }

    if (*lista != NULL) {
        aux = *lista;
        while ((*aux).prox != NULL) {
            if (strcmp((*(*aux).prox).nome, nome) == 0) {
                remover = (*aux).prox;
                (*aux).prox = (*remover).prox;
                free(remover);
                encontrou = 1;
            } else {
                aux = (*aux).prox;
            }
        }
    }

    if (encontrou) {
        printf("Nome '%s' removido da lista.\n", nome);
    } else {
        printf("Nome '%s' nao encontrado.\n", nome);
    }
}

//por posição (remover apenas o nome daquela posição)
void remover_posicao(Pessoa **lista, int pos) {
    Pessoa *remover = NULL;
    Pessoa *aux = *lista;
    int i = 1;
    
    if (*lista == NULL || pos < 1) {
        printf("Posicao invalida ou lista vazia.\n");
        return;
    }

    if (pos == 1) {
        remover = *lista;
        *lista = (**lista).prox;
    } 
    else {
        while ((*aux).prox != NULL && i < pos-1) {
            aux = (*aux).prox;
            i++;
        }

        if ((*aux).prox != NULL) {
            remover = (*aux).prox;
            (*aux).prox = (*(*aux).prox).prox;
        } else {
            printf("Posicao %d nao encontrada.\n", pos);
            return;
        }
    }

    if (remover != NULL) {
        printf("Elemento na posicao %d (%s) removido.\n", pos, (*remover).nome);
        free(remover);
    }
}

//exibir lista
void print_lista(Pessoa **lista) {
    Pessoa *atual = *lista;
    
    printf("\nLista Encadeada:\n");
    while(atual != NULL) {
        printf("%s ", (*atual).nome);
        atual = (*atual).prox;
    }
}

int main()
{
    Pessoa *lista = NULL;
    
    insere_ordenado(&lista, "Fernando");
    insere_ordenado(&lista, "Gabriel");
    insere_ordenado(&lista, "Augusto");
    insere_ordenado(&lista, "Felipe");
    insere_ordenado(&lista, "Caio");
    insere_ordenado(&lista, "Felipe");
    
    remover_nome(&lista, "Felipe");
    remover_posicao(&lista, 1);
    
    print_lista(&lista);

    return 0;
}