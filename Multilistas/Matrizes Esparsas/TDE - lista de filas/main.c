#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define V 6
#define N 3

typedef struct Impressora {
    int inicio, fim, qtd;
    char fila[V][50];
} Impressora;

void inicia_impressoras(Impressora imp[]) {
    for (int i = 0; i < N; i++) {
        imp[i].inicio = 0;
        imp[i].fim = 0;
        imp[i].qtd = 0;
    }
}

void mostrar_fila(Impressora imp[], int num_imp) {
    printf("Fila da impressora %d: ", num_imp + 1);

    if (imp[num_imp].qtd == 0) {
        printf("[vazia]\n");
        return;
    }

    for (int i = 0; i < imp[num_imp].qtd; i++) {
        int idx = (imp[num_imp].inicio + i) % V;
        printf("%s ", imp[num_imp].fila[idx]);
    }

    printf("\n\n");
}

void enviar_documento(Impressora imp[], int num_imp, char doc[]) {
    if (imp[num_imp].qtd == V) {
        printf("\nFila cheia na impressora %d\n", num_imp + 1);
        return;
    }

    strcpy(imp[num_imp].fila[imp[num_imp].fim], doc);
    imp[num_imp].fim = (imp[num_imp].fim + 1) % V;
    imp[num_imp].qtd++;

    printf("Documento '%s' enfileirado na impressora %d\n", doc, num_imp + 1);
    mostrar_fila(imp, num_imp);
}

void imprimir(Impressora imp[], int num_imp) {
    if (imp[num_imp].qtd == 0) {
        printf("\nFila vazia na impressora %d\n", num_imp + 1);
        return;
    }

    printf("Imprimindo na impressora %d: %s\n", num_imp + 1, imp[num_imp].fila[imp[num_imp].inicio]);

    imp[num_imp].inicio = (imp[num_imp].inicio + 1) % V;
    imp[num_imp].qtd--;
    mostrar_fila(imp, num_imp);
}

void cancelar(Impressora imp[], int num_imp, char doc[]) {
    if (imp[num_imp].qtd == 0) {
        printf("\nFila vazia na impressora %d\n", num_imp + 1);
        return;
    }

    int pos = -1;

    for (int i = 0; i < imp[num_imp].qtd; i++) {
        int idx = (imp[num_imp].inicio + i) % V;
        if (strcmp(imp[num_imp].fila[idx], doc) == 0) {
            pos = idx;
            break;
        }
    }

    if (pos == -1) {
        printf("Documento nao encontrado na impressora %d\n", num_imp + 1);
        return;
    }

    int atual = pos;
    while (atual != imp[num_imp].fim) {
        int prox = (atual + 1) % V;
        if (prox == imp[num_imp].fim) break;

        strcpy(imp[num_imp].fila[atual], imp[num_imp].fila[prox]);
        atual = prox;
    }

    imp[num_imp].fim = (imp[num_imp].fim - 1 + V) % V;
    imp[num_imp].qtd--;

    printf("Documento '%s' cancelado na impressora %d\n", doc, num_imp + 1);
    mostrar_fila(imp, num_imp);
}

int main() {
    Impressora impressoras[N];

    inicia_impressoras(impressoras);

    enviar_documento(impressoras, 0, "Doc1");
    enviar_documento(impressoras, 0, "Doc2");
    enviar_documento(impressoras, 1, "DocA");

    imprimir(impressoras, 0);

    cancelar(impressoras, 0, "Doc2");

    imprimir(impressoras, 0);

    return 0;
}