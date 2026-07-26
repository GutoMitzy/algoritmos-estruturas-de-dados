#include<stdio.h>
#include <stdlib.h>
#include <limits.h>
#define V 10

//Inicia a matriz
void init(int arr[][V]){
    int i,j;
    for(i = 0; i < V; i++)
        for(j = 0; j < V; j++)
            arr[i][j] = -1;
}

//Adicionar vértice
void addEdge_nao_dirigido(int arr[][V], int src, int dest, int peso){
    arr[src][dest] = peso;
    arr[dest][src]= peso;
}

void addEdge_dirigido(int arr[][V], int src, int dest, int peso){
    arr[src][dest] = peso;
}

//Mostra a Matriz
void printAdjMatrix(int arr[][V]){
     int i, j;
     
     printf("Matriz de Adjacência:\n");

     for(i = 0; i < V; i++){
         for(j = 0; j < V; j++){
             printf("%d ", arr[i][j]);
         }
         printf("\n");
     }
     printf("\n");
}

int cor_disponivel(int arr[][V], int cores_int[], int v_atual, int cor_atual) {
    int i;
    for(i=0;i<V;i++) {
        if(arr[v_atual][i]!=-1 && cor_atual == cores_int[i]) {
            return 0;
        }
    }
    return 1;
}

int coloracao_util(int arr[][V], int cores_int[], int max_cores, int v_atual) {
    int i;
    
    if(v_atual == V) return 1;
    
    for(i=1; i<=max_cores; i++) {
        if(cor_disponivel(arr, cores_int, v_atual, i)) {
            cores_int[v_atual] = i;
            
            if(coloracao_util(arr, cores_int, max_cores, v_atual+1)) {
                return 1;
            }
            
            cores_int[v_atual]=0;
        }
    }
    
    return 0;
}

//Algoritmo de coloração
void coloracao_grafo(int arr[][V], char cores[][20]) {
    int cores_int[V] = {0};
    int k;

    for(k = 1; k <= V; k++) {
        for(int i = 0; i < V; i++) cores_int[i] = 0;

        if(coloracao_util(arr, cores_int, k, 0)) {
            for(int i = 0; i < V; i++) {
                printf("Vértice %d | cor_int: %d | cor: %s\n", i,cores_int[i], (cores_int[i] < 7) ? cores[cores_int[i]] : cores[0]);
            }
            printf("\nNumero cromático mínimo: %d\n\n", k);
            return;
        }
    }
}

int main(){
    int adjMatrix[V][V];
    
    char cores[7][20] = {
        "Cor não definida",
        "azul",
        "vermelho",
        "verde",
        "rosa",
        "amarelo",
        "roxo"
    };
    
    init(adjMatrix);
    addEdge_nao_dirigido(adjMatrix, 0, 2, 0);
    addEdge_nao_dirigido(adjMatrix, 1, 3, 0);
    addEdge_nao_dirigido(adjMatrix, 2, 3, 0);
    addEdge_nao_dirigido(adjMatrix, 4, 5, 0);
    addEdge_nao_dirigido(adjMatrix, 4, 9, 0);
    addEdge_nao_dirigido(adjMatrix, 5, 6, 0);
    addEdge_nao_dirigido(adjMatrix, 6, 7, 0);
    addEdge_nao_dirigido(adjMatrix, 7, 8, 0);
    addEdge_nao_dirigido(adjMatrix, 6, 9, 0);
    addEdge_nao_dirigido(adjMatrix, 8, 9, 0);
    printAdjMatrix(adjMatrix);
    
    coloracao_grafo(adjMatrix, cores);

    return 0;
}
