#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define V 50
#define H 26

typedef struct ListaEncadeada{
    char nome[20];
    struct ListaEncadeada *prox;
} ListaEncadeada;

void print_tabela_hash(ListaEncadeada *hash[]) {
    int i;
    ListaEncadeada *aux = NULL;
    
    for(i=0;i<H;i++) {
        aux = hash[i];
        if(aux == NULL) {
            continue;
        } else {
            printf("Cidades que começam com '%c':\n", i+'A');
            while(aux!=NULL) {
            printf("%s / ", aux->nome);
            aux = aux->prox;
        }
        }
        
        printf("\n\n");
    }
}

void armazena_hash(char tabela[][V], ListaEncadeada *hash[]) {
    //  SEPARAÇÃO DA TABELA HASH SEGUINDO ALFABETO:
    
    int num_hash, i;
    
    for(i=0;i<V;i++) {
        ListaEncadeada *novo = (ListaEncadeada*)malloc(sizeof(ListaEncadeada));
        
        strcpy(novo->nome, tabela[i]);
        novo->prox = NULL;
        
        int num_hash = tabela[i][0] - 'A';
        
        
       if(hash[num_hash]==NULL) {
           hash[num_hash] = novo;
       } else {
           ListaEncadeada *aux = hash[num_hash];
           
           while(aux->prox!=NULL) {
               aux = aux->prox;
           }
           
           aux->prox = novo;
           
       }
    }
}

void busca_hash(ListaEncadeada *hash[], char *nome) {
    int index = nome[0] - 'A';

    printf("Buscando '%s' no índice: '%d'\n", nome, index);

    ListaEncadeada *aux = hash[index];

    while(aux != NULL) {
        if(strcmp(aux->nome, nome) == 0) {
            printf("Cidade '%s' encontrada!\n\n", aux->nome);
            return;
        }
        aux = aux->prox;
    }

    printf("Não foi possível encontrar '%s'!\n\n", nome);
}

int main()
{
    char cidades[V][V]={
        "Sao Paulo","Campinas","Santos","Sorocaba","Ribeirao Preto",
        "Bauru","Piracicaba","Guarulhos","Osasco","Jundiai",
        
        "Rio de Janeiro","Niteroi","Petropolis","Volta Redonda","Macae",
        "Campos","Angra dos Reis","Cabo Frio","Nova Friburgo","Belford Roxo",
        
        "Belo Horizonte","Uberlandia","Juiz de Fora","Contagem","Betim",
        "Montes Claros","Ipatinga","Divinopolis","Sete Lagoas","Varginha",
        
        "Porto Alegre","Caxias do Sul","Pelotas","Santa Maria","Passo Fundo",
        "Rio Grande","Novo Hamburgo","Gravatai","Bento Goncalves","Uruguaiana",
        
        "Curitiba","Londrina","Maringa","Foz do Iguacu","Cascavel",
        "Ponta Grossa","Guarapuava","Paranagua","Toledo","Apucarana"
    };
    
    ListaEncadeada *hash[H] = {NULL};
    
    armazena_hash(cidades, hash);
    //print_tabela_hash(hash);
    
    busca_hash(hash, "Caxias do Sul");
    busca_hash(hash, "Rio de Janeiro");
    busca_hash(hash, "Cascavel");

    return 0;
}