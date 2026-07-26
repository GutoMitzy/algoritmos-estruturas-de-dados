#include <stdio.h>
#include <stdlib.h>

typedef struct noA {
    int info;
    struct noA *esq;
    struct noA *dir;
} TNoA;

TNoA *criaNo(int valor) {
    TNoA *novo = (TNoA *)malloc(sizeof(TNoA));
    novo->info = valor;
    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

void inserir(TNoA **raiz, int valor) {
    if (*raiz == NULL) {
        *raiz = criaNo(valor);
        return;
    }

    if (valor < (*raiz)->info)
        inserir(&((*raiz)->esq), valor);

    else if (valor > (*raiz)->info)
        inserir(&((*raiz)->dir), valor);
}

void imprimeImparesDecrescente(TNoA *raiz) {
    if (raiz != NULL) {
        imprimeImparesDecrescente(raiz->dir);

        if (raiz->info % 2 != 0)
            printf("%d ", raiz->info);

        imprimeImparesDecrescente(raiz->esq);
    }
}

TNoA *maiorEsquerda(TNoA *raiz) {
    while (raiz->dir != NULL)
        raiz = raiz->dir;

    return raiz;
}

void remover(TNoA **raiz, int valor) {
    if (*raiz == NULL)
        return;

    if (valor < (*raiz)->info)
        remover(&((*raiz)->esq), valor);

    else if (valor > (*raiz)->info)
        remover(&((*raiz)->dir), valor);

    else {
        if ((*raiz)->esq == NULL && (*raiz)->dir == NULL) {
            free(*raiz);
            *raiz = NULL;
        }

        else if ((*raiz)->esq == NULL) {
            TNoA *aux = *raiz;
            *raiz = (*raiz)->dir;
            free(aux);
        }

        else if ((*raiz)->dir == NULL) {
            TNoA *aux = *raiz;
            *raiz = (*raiz)->esq;
            free(aux);
        }

        else {
            TNoA *aux = maiorEsquerda((*raiz)->esq);
            (*raiz)->info = aux->info;
            remover(&((*raiz)->esq), aux->info);
        }
    }
}

void imprimeArvore(TNoA *raiz) {
    if (raiz != NULL) {
        imprimeArvore(raiz->esq);
        printf("%d ", raiz->info);
        imprimeArvore(raiz->dir);
    }
}

int main() {
    TNoA *raiz = NULL;

    inserir(&raiz, 50);
    inserir(&raiz, 32);
    inserir(&raiz, 70);
    inserir(&raiz, 21);
    inserir(&raiz, 43);
    inserir(&raiz, 66);
    inserir(&raiz, 80);
    inserir(&raiz, 35);
    inserir(&raiz, 45);

    printf("Impares em ordem decrescente:\n");
    imprimeImparesDecrescente(raiz);

    //Remover nó 43:
    remover(&raiz, 43);

    printf("\n\nValores na árvore binária:\n");
    imprimeArvore(raiz);

    return 0;
}