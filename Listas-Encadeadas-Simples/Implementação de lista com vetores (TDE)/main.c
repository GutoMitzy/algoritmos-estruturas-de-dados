#include <stdio.h>
#include <string.h>

#define V 20

typedef struct Carta{
    int num;
    char naipe[10];
} tCarta;

int tot_num[14] = {0};

void recebe_carta(tCarta cartas[], int *tam, int num, char naipe[]) {
    int i;
    tCarta aux;
    
    
    if(tot_num[num] == 4 || (num < 1 || num > 13) || *tam >= V) {
        printf("Erro ao receber carta '%d de %s'!\n\n", num, naipe);
        return;
    }
    
    if(tot_num[num]>=1) {
        for(i=0;i<*tam;i++) {
           if(strcmp(cartas[i].naipe, naipe) == 0 && cartas[i].num == num) {
               printf("Erro ao receber carta '%d de %s'!\n\n", num, naipe);
               return;
           } 
        }
    }
    tot_num[num]++;
    
    cartas[*tam].num = num;
    strcpy(cartas[*tam].naipe, naipe);
    i=*tam;
    while(i>0 && cartas[i].num < cartas[i-1].num) {
        aux = cartas[i];
        cartas[i] = cartas[i-1];
        cartas[i-1] = aux;
        i--;
    }
    
    (*tam)++;
}

void ver_lista_cartas(tCarta cartas[], int tam) {
    int i;
    
    for(i=0;i<tam;i++) {
        printf("Número: %d\nNaipe: %s\n\n", cartas[i].num, cartas[i].naipe);
    }
}

void remover_carta(tCarta cartas[], int *tam, int num, char naipe[]) {
    int i, j, removeu=0;
    
    for(i=0;i<*tam;i++) {
        if(cartas[i].num == num && strcmp(cartas[i].naipe, naipe) == 0) {
            removeu = 1;
            tot_num[num]--;
            for(j=i; j<*tam-1; j++) {
                cartas[j] = cartas[j+1];
            }
            (*tam)--;
            break;
        }
    }
    if(!removeu) {
        printf("Erro ao remover!");
    }
}

void exibe_trincas(tCarta cartas[], int tam) {
    tCarta trincas[10];
    int i, tam_trincas=0;

    for(i = 0; i < tam - 2; i++) {
        if(cartas[i].num == cartas[i+1].num && cartas[i].num == cartas[i+2].num) {
            trincas[tam_trincas++] = cartas[i];
            trincas[tam_trincas++] = cartas[i+1];
            trincas[tam_trincas++] = cartas[i+2];

            i += 2;
        }
    }
    if(tam_trincas==0) {
        printf("Não há cartas suficientes para uma trinca!");
    }

    ver_lista_cartas(trincas, tam_trincas);
}

void exibe_sequencia(tCarta cartas[], int tam) {
    tCarta cartas_sequencia[20];
    int i = 0, j, tam_sequencia = 0;

    while(i < tam) {
        int num = cartas[i].num;
        int cont = 1;

        while(num + cont <= 13 && tot_num[num + cont] > 0) {
            cont++;
        }

        if(cont >= 3) {
            for(j = 0; j < cont; j++) {
                for(int k = 0; k < tam; k++) {
                    if(cartas[k].num == num + j) {
                        cartas_sequencia[tam_sequencia++] = cartas[k];
                        break;
                    }
                }
            }

            i += cont;
        } else {
            i += tot_num[num];
        }
    }
    
    if(tam_sequencia==0) {
        printf("Não há cartas suficientes para uma sequência!");
    }

    ver_lista_cartas(cartas_sequencia, tam_sequencia);
}

void exibe_naipe(tCarta cartas[], int tam, char naipe[]) {
    int i, tam_naipe=0;
    tCarta cartas_naipe[13];
    
    for(i=0;i<tam;i++) {
        if(strcmp(cartas[i].naipe, naipe)==0) {
            cartas_naipe[tam_naipe++] = cartas[i];
        }
    }
    
    if(tam_naipe==0) {
        printf("Não há cartas desse naipe!");
    }
    
    ver_lista_cartas(cartas_naipe, tam_naipe);
}

int main()
{
    tCarta cartas[V];
    int tam = 0, tam_trincas=0, tam_naipe=0, tam_sequencia=0;
    
    recebe_carta(cartas, &tam, 5, "ouros");
    recebe_carta(cartas, &tam, 5, "paus");
    recebe_carta(cartas, &tam, 5, "espadas");
    recebe_carta(cartas, &tam, 2, "paus");
    recebe_carta(cartas, &tam, 7, "ouros");
    recebe_carta(cartas, &tam, 8, "ouros");
    recebe_carta(cartas, &tam, 2, "espadas");
    
    //ver_lista_cartas(cartas, tam);
    //remover_carta(cartas, &tam, 2, "espadas");
    //exibe_trincas(cartas, tam);
    //exibe_naipe(cartas, tam, "copas");
    //exibe_sequencia(cartas, tam);

    return 0;
}