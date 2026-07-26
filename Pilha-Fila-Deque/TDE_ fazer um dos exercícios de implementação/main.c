#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define V 200

// PILHA C/ VETOR
char pilha[V][V];
int index_p = -1;

// EMPILHAR PILHA C/ VETOR
void empilha(char palavra[]) {
    strcpy(pilha[++index_p], palavra);
}

// DESEMPILHAR PILHA C/ VETOR
char *desempilha() {
    char *saida = pilha[index_p];
    index_p--;
    
    return saida;
}

// PRINT PILHA C/ VETOR
void print_texto_inverso(char texto[], char *separador) {
    char *p = strtok(texto, separador);
    char *palavra;
    
    while(p != NULL) {
        empilha(p);
        p = strtok(NULL, separador);
    }
    printf("\n");
    while(index_p >= 0) {
        palavra = desempilha();
        printf("%s ", palavra);
    }
}

int main()
{
    //Ex.: Pilhas são formas restritas de listas onde elementos só podem ser inseridos e removidos em posições pré-determinadas.
    char texto[V];
    
    printf("Digite o texto:\n");
    scanf("%[^\n]", texto);

    print_texto_inverso(texto, " ,.;:!");
    
    return 0;
}