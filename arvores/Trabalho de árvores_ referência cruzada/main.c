/* 
Utilizei a IA Claude para me auxiliar nesse trabalho, em sua versão SONNET 4.6. 
Usei para gerar um passo-a-passo do funcionamento do balanceamento da AVL, para me guiar ao programar
o fluxo de uma função a outra. Ele me descreveu o que o código precisava: "A função de balanceamento busca o fator de balanceamento; 
verifica qual caso de rotação se encaixa; atualiza a altura da avl" e montou um algoritmo que estabelecia os retornos adequados.
Também me ajudou a estabelecer nas funções de EXIBE, para serem fáceis de definir a exibição de contadores (ou não) e de ser na ordem 
invertida (ou não), de forma que forneci o código de exibir geral e ele adicionou os casos condicionais.
Por fim, pedi que me indicasse sugestões do código completo, onde alterei algumas funções para serem separadas e, assim, facilitar o
uso/visualização, evitando algumas repetições que passaram despercebidas.
*/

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

int maior(int a, int b) {
    return a > b ? a : b;
}

int altura(NodoAVL *n) {
    return n ? n->altura : 0;
}

void atualiza_altura(NodoAVL *n) {
    n->altura = maior(altura(n->esq), altura(n->dir)) + 1;
}

int fator_balanceamento(NodoAVL *n) {
    return n ? altura(n->esq) - altura(n->dir) : 0;
}

//ROTAÇÕES
NodoAVL *rotacao_direita(NodoAVL *y) {
    NodoAVL *x = y->esq;
    NodoAVL *T2 = x->dir;
    
    x->dir = y;
    y->esq = T2;
    
    atualiza_altura(y);
    atualiza_altura(x);
    
    return x;
}

NodoAVL *rotacao_esquerda(NodoAVL *x) {
    NodoAVL *y = x->dir;
    NodoAVL *T2 = y->esq;
    
    y->esq = x;
    x->dir = T2;
    
    atualiza_altura(x);
    atualiza_altura(y);
    
    return y;
}

NodoAVL *balancear(NodoAVL *n) {
    if (n == NULL) {
        return NULL;
    }
    
    atualiza_altura(n);
    int fator_b = fator_balanceamento(n);

    // esq-esq
    if (fator_b > 1 && fator_balanceamento(n->esq) >= 0)
        return rotacao_direita(n);

    // esq-dir
    if (fator_b > 1 && fator_balanceamento(n->esq) < 0) {
        n->esq = rotacao_esquerda(n->esq);
        return rotacao_direita(n);
    }

    // dir-dir
    if (fator_b < -1 && fator_balanceamento(n->dir) <= 0)
        return rotacao_esquerda(n);

    // dir-esq 
    if (fator_b < -1 && fator_balanceamento(n->dir) > 0) {
        n->dir = rotacao_direita(n->dir);
        return rotacao_esquerda(n);
    }

    return n;
}

//adicionar nova letra na lista caso não tenha; retornar o nodo que pertence à letra
NodoLetra *obter_letra(char letra) {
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

NodoAVL *insere_avl(NodoAVL *raiz, char *palavra) {
    if (!raiz) { //Cria a raiz inicialmente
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

void INSERE(char *palavra) {
    if (!palavra) return;
    
    char letra = palavra[0];
    NodoLetra *nl = obter_letra(letra);
    
    nl->raiz = insere_avl(nl->raiz, palavra);
}

NodoAVL *busca_avl(NodoAVL *raiz, char *palavra) {
    if (!raiz) return NULL;
    
    int cmp = strcmp(palavra, raiz->palavra);
    if (cmp > 0) {
        return busca_avl(raiz->dir, palavra);
    } else if (cmp < 0) {
        return busca_avl(raiz->esq, palavra);
    }
    
    return raiz;
}

int CONSULTA(char *palavra) {
    char letra = palavra[0];
    NodoLetra *atual = lista_letras;
    
    while (atual && atual->letra != letra) {
        atual = atual->prox;
    }
    
    if (!atual) {
        printf("CONSULTA '%s': palavra nao encontrada.\n", palavra);
        return 0;
    }
    
    NodoAVL *n = busca_avl(atual->raiz, palavra);
    if (!n) {
        printf("CONSULTA '%s': palavra nao encontrada.\n", palavra);
        return 0;
    }
    
    printf("CONSULTA '%s': %d ocorrencia(s).\n", palavra, n->ocorrencias);
    return n->ocorrencias;
}

NodoAVL *remove_avl(NodoAVL *raiz, char *palavra) {
    if (!raiz)
        return NULL;

    int cmp = strcmp(palavra, raiz->palavra);

    if (cmp < 0) {
        raiz->esq = remove_avl(raiz->esq, palavra);
    } else if (cmp > 0) {
        raiz->dir = remove_avl(raiz->dir, palavra);
    } else {
        if (!raiz->esq || !raiz->dir) {
            NodoAVL *temp = NULL;
            
            if (raiz->esq != NULL) {
                temp = raiz->esq;
            } else {
                temp = raiz->dir;
            }
            
            free(raiz);
            return temp;
        }

        NodoAVL *suc = raiz->dir;
        while (suc->esq) {
            suc = suc->esq;
        }

        strcpy(raiz->palavra, suc->palavra);
        raiz->ocorrencias = suc->ocorrencias;

        raiz->dir = remove_avl(raiz->dir, suc->palavra);
    }

    return balancear(raiz);
}

void REMOVE(char *palavra) {
    char letra = palavra[0];
    NodoLetra *atual = lista_letras;
    
    while (atual && atual->letra != letra) {
        atual = atual->prox;
    }
    
    if (!atual) {
        printf("REMOVE '%s': letra nao encontrada na lista.\n", palavra);
        return;
    }
    
    NodoAVL *n = busca_avl(atual->raiz, palavra);
    if (!n) {
        printf("REMOVE '%s': palavra nao encontrada.\n", palavra);
        return;
    }
    
    atual->raiz = remove_avl(atual->raiz, palavra);
    printf("REMOVE '%s': removida com sucesso.\n", palavra);
}

int conta_nos(NodoAVL *raiz) {
    if (!raiz) return 0;
    return 1 + conta_nos(raiz->esq) + conta_nos(raiz->dir);
}

int CONTA() {
    int total = 0;
    NodoLetra *atual = lista_letras;
    
    while (atual) {
        total += conta_nos(atual->raiz);
        atual = atual->prox;
    }
    
    printf("CONTA: %d palavra(s) unica(s) na estrutura.\n", total);
    return total;
}

int soma_ocorrencias(NodoAVL *raiz) {
    if (!raiz) return 0;
    
    return raiz->ocorrencias + soma_ocorrencias(raiz->esq) + soma_ocorrencias(raiz->dir);
}

int CONTA_OCORRENCIAS() {
    int total = 0;
    NodoLetra *atual = lista_letras;
    
    while (atual) {
        total += soma_ocorrencias(atual->raiz);
        atual = atual->prox;
    }
    
    printf("CONTA_OCORRENCIAS: %d ocorrencia(s) no total.\n", total);
    return total;
}

void exibe_ordenado(NodoAVL *raiz, int com_contador, int invertido) {
    if (!raiz) return;
    
    if (!invertido) {
        exibe_ordenado(raiz->esq, com_contador, invertido);
        
        if (com_contador) {
            printf("  %s (%d)\n", raiz->palavra, raiz->ocorrencias);
        } else {
            printf("  %s\n", raiz->palavra);
        }
        
        exibe_ordenado(raiz->dir, com_contador, invertido);
    } else {
        exibe_ordenado(raiz->dir, com_contador, invertido);
        
        if (com_contador) {
            printf("  %s (%d)\n", raiz->palavra, raiz->ocorrencias);
        } else {
            printf("  %s\n", raiz->palavra);
        }
        
        exibe_ordenado(raiz->esq, com_contador, invertido);
    }
}

void EXIBE_PALAVRAS(int com_contador, int invertido) {
    int i;
    
    printf("EXIBE_PALAVRAS (%s, %s):\n",
           com_contador ? "com contadores" : "so palavras",
           invertido ? "Z->A" : "A->Z");

    if (!invertido) {
        NodoLetra *atual = lista_letras;
        
        while (atual) {
            exibe_ordenado(atual->raiz, com_contador, 0);
            atual = atual->prox;
        }
    } else {
        NodoLetra *letras[26];
        int n = 0;
        NodoLetra *atual = lista_letras;
        
        while (atual) { 
            letras[n++] = atual; 
            atual = atual->prox; 
        }
        
        for (i=n-1;i>=0;i--) {
            exibe_ordenado(letras[i]->raiz, com_contador, 1);
        }
    }
}

void EXIBE_PALAVRAS_LETRA(char letra, int com_contador, int invertido) {
    printf("EXIBE_PALAVRAS_LETRA '%c' (%s, %s):\n", letra,
           com_contador ? "com contadores" : "so palavras",
           invertido ? "Z->A" : "A->Z");
           
    NodoLetra *atual = lista_letras;
    
    while (atual && atual->letra != letra) {
        atual = atual->prox;
    }
    
    if (!atual || !atual->raiz) {
        printf("!!!!(nenhuma palavra com a letra '%c')!!!!\n", letra);
        return;
    }
    
    exibe_ordenado(atual->raiz, com_contador, invertido);
}

int maior_ocorrencia_avl(NodoAVL *raiz) {
    if (!raiz) return 0;
    
    int esq = maior_ocorrencia_avl(raiz->esq);
    int dir = maior_ocorrencia_avl(raiz->dir);
    int m;
    
    if(raiz->ocorrencias > esq) {
        m = raiz->ocorrencias;
    } else {
        m = esq;
    }
    
    return m > dir ? m : dir;
}

void exibe_com_ocorrencia(NodoAVL *raiz, int alvo) {
    if (!raiz) return;
    
    exibe_com_ocorrencia(raiz->esq, alvo);
    
    if (raiz->ocorrencias == alvo) {
        printf("  %s (%d)\n", raiz->palavra, raiz->ocorrencias);
    }
    
    exibe_com_ocorrencia(raiz->dir, alvo);
}

void MAIOR_NRO_OCORRENCIAS() {
    int maior = 0;
    NodoLetra *atual = lista_letras;
    
    while (atual) {
        int m = maior_ocorrencia_avl(atual->raiz);
        if (m > maior) maior = m;
        atual = atual->prox;
    }
    
    printf("MAIOR_NRO_OCORRENCIAS (%d ocorrencia(s)):\n", maior);
    atual = lista_letras;
    
    while (atual) {
        exibe_com_ocorrencia(atual->raiz, maior);
        atual = atual->prox;
    }
}

//pre-ordem: raiz-esq-dir
void exibe_preordem(NodoAVL *raiz) {
    if (!raiz) return;
    
    printf("  %s (%d)\n", raiz->palavra, raiz->ocorrencias);
    
    exibe_preordem(raiz->esq);
    exibe_preordem(raiz->dir);
}

void EXIBE_PREFIXADO(char letra) {
    NodoLetra *atual = lista_letras;
    
    printf("EXIBE_PREFIXADO '%c' (pre-ordem):\n", letra);
    
    while (atual && atual->letra != letra) {
        atual = atual->prox;
    }
    
    if (!atual || !atual->raiz) {
        printf("!!!!(nenhuma palavra com a letra '%c')!!!!\n", letra);
        return;
    }
    
    exibe_preordem(atual->raiz);
}

//exibe a altura da avl de uma letra; verificar o balanceamento da árvore
void EXIBE_ALTURA_AVL(char letra) {
    NodoLetra *atual = lista_letras;
    
    while (atual && atual->letra != letra) {
        atual = atual->prox;
    }    
    
    if (!atual) {
        printf("EXIBE_ALTURA_AVL '%c': letra nao encontrada.\n", letra);
    } else {
        printf("EXIBE_ALTURA_AVL '%c': altura = %d\n", letra, altura(atual->raiz));
    }
}

void criar_avl_texto(char *texto) {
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
    
    criar_avl_texto(texto);

    //MENU DE OPERAÇÕES
    //INSERE("zebra");
    
    //CONSULTA("gato");
    //CONSULTA("menino");
    //CONSULTA("rua");
    //CONSULTA("zebra");
    
    //REMOVE("gato");

    //CONTA();

    //CONTA_OCORRENCIAS();
    
    //parametros: contador, inversao
    //EXIBE_PALAVRAS(1, 1);
    //EXIBE_PALAVRAS(0, 1);

    //EXIBE_PALAVRAS_LETRA('m', 1, 0);
    //EXIBE_PALAVRAS_LETRA('c', 0, 1);

    //MAIOR_NRO_OCORRENCIAS();

    //EXIBE_PREFIXADO('g');
    //EXIBE_PREFIXADO('m');

    //operacao extra
    //EXIBE_ALTURA_AVL('m');
    //EXIBE_ALTURA_AVL('c');
    //EXIBE_ALTURA_AVL('p');

    return 0;
}