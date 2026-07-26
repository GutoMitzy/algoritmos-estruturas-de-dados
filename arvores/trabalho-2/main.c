#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct NodoAVL {
    char palavra[50];
    int ocorrencias;
    int altura;
    struct NodoAVL *esq;
    struct NodoAVL *dir;
} NodoAVL;

typedef struct NodoLetra {
    char letra;
    NodoAVL *raiz;
    struct NodoLetra *prox;
} NodoLetra;

NodoLetra *lista_letras = NULL;

int altura(NodoAVL *n) {
    return n ? n->altura : 0;
}

void atualiza_altura(NodoAVL *n) {
    n->altura = maior(altura(n->esq), altura(n->dir)) + 1;
}

int fator_balanceamento(NodoAVL *n) {
    return n ? altura(n->esq) - altura(n->dir) : 0;
}

void rotacao_direita() {

}

void rotacao_esquerda() {

}

NodoAVL *balancear(NodoAVL *n) {
    atualiza_altura(n);
    int fator = fator_balanceamento(n);

    // esq-esq
    if (fator > 1 && fator_balanceamento(n->esq) >= 0)
        return rotacao_direita(n);

    // esq-dir
    if (fator > 1 && fator_balanceamento(n->esq) < 0) {
        n->esq = rotacao_esquerda(n->esq);
        return rotacao_direita(n);
    }

    // dir-dir 
    if (fator < -1 && fator_balanceamento(n->dir) <= 0)
        return rotacao_esquerda(n);

    // dir-esq 
    if (fator < -1 && fator_balanceamento(n->dir) > 0) {
        n->dir = rotacao_direita(n->dir);
        return rotacao_esquerda(n);
    }

    return n;
}

NodoAVL *insere_avl(NodoAVL *raiz, char *palavra) {
    if (!raiz) {
        NodoAVL *novo = (NodoAVL *)malloc(sizeof(NodoAVL));
        
        strcpy(novo->palavra, palavra);
        novo->ocorrencias = 1;
        novo->altura = 1;
        novo->esq = NULL;
        novo->dir = NULL;
        
        return novo;
    }

    int cmp = strcmp(palavra, raiz->palavra);
    if (cmp < 0) {
        raiz->esq = insere_avl(raiz->esq, palavra);
    } else if (cmp > 0) {
        raiz->dir = insere_avl(raiz->dir, palavra);
    } else {
        raiz->ocorrencias++;
        return raiz;
    }

    return balancear(raiz);
}

//adicionar nova letra na lista caso não tenha; retornar o nodo que pertence à letra
void *nodo_letra(char letra) {
    NodoLetra *atual = lista_letras;
    NodoLetra *anterior = NULL;

    while (atual && atual->letra < letra) {
        anterior = atual;
        atual = atual->prox;
    }

    if (atual && atual->letra == letra) {
        return atual;
    }

    NodoLetra *novo = (NodoLetra*)malloc(sizeof(NodoLetra));
    novo->letra = letra;
    novo->raiz = NULL;
    novo->prox = atual;

    if (anterior) {
        anterior->prox = novo;
    } else {
        lista_letras = novo;
    }
    
    return novo;
}

void INSERE(char *palavra) {
    if (!palavra) return;
    
    char letra = palavra[0];
    NodoLetra *nl = nodo_letra(letra);
    
    nl->raiz = insere_avl(nl->raiz, palavra);
}

void processar_texto(const char *texto) {
    char copia[4096];
    strcpy(copia, texto);

    char *token = strtok(copia, " ");
    while (token) {
        char palavra[50];
        strcpy(palavra, token);
        INSERE(palavra);

        token = strtok(NULL, " ");
    }
}

int main(void) {
    char texto[] = 
    "o menino viu o gato no muro o gato pulo o muro e foi para a rua "
    "a rua estava deserta e o gato correu rapido o menino correu atras do gato "
    "mas o gato sumiu na noite a noite estava escura e o menino sentiu medo "
    "o medo fez o menino voltar para a casa a casa estava quente e o pai do menino "
    "estava na sala o pai perguntou do gato e o menino disse que o gato fugiu "
    "para a rua entao o pai e o menino foram procurar o gato de novo no muro";

    processar_texto(texto);

    /*
    CONSULTA("gato");
    CONSULTA("menino");
    CONSULTA("rua");
    CONSULTA("zebra");

    CONTA();

    CONTA_OCORRENCIAS();

    EXIBE_PALAVRAS(1, 0);
    EXIBE_PALAVRAS(0, 1);

    EXIBE_PALAVRAS_LETRA('m', 1, 0);
    EXIBE_PALAVRAS_LETRA('p', 0, 1);

    MAIOR_NRO_OCORRENCIAS();

    EXIBE_PREFIXADO('g');
    EXIBE_PREFIXADO('c');
    */

    return 0;
}