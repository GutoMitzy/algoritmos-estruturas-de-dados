#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define V 6

//Inicia a matriz
void init(int arr[][V]){
    int i,j;
    for(i = 0; i < V; i++)
        for(j = 0; j < V; j++)
            arr[i][j] = 0;
}
void addEdge_dirigido(int arr[][V], int src, int dest){
    arr[src][dest] = 1;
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

int pilha_index=0;
void empilha(int pilha[V], int v) {
    pilha[pilha_index++] = v;
}

int desempilha(int pilha[V]) {
    return pilha[--pilha_index];
}

int pilha_vazia(int pilha[V]) {
    return pilha_index == 0;
}

void encontra_topologica(int v, int arr[][V], int visited[V], int pilha[V]) {
    int i;
    visited[v] = 1;

    for(i = 0; i < V; i++) {
        if(arr[v][i] && !visited[i]) {
            encontra_topologica(i, arr, visited, pilha);
        }
    }

    empilha(pilha, v);
}

//Ordenação Topológica
void ordenacao_topologica(int arr[][V]) {
    int visited[V] = {0};
    int pilha[V];
    int i;

    for(i=0;i<V;i++) {
        if(!visited[i]) {
            encontra_topologica(i, arr, visited, pilha);
        }
    }

    printf("Ordenacao Topologica:\n");
    while(!pilha_vazia(pilha)) {
        printf("%d ", desempilha(pilha));
    }
}

int main()
{
    int adjMatrix[V][V];
    init(adjMatrix);
    
    addEdge_dirigido(adjMatrix, 0, 1);
    addEdge_dirigido(adjMatrix, 0, 2);
    addEdge_dirigido(adjMatrix, 0, 3);
    addEdge_dirigido(adjMatrix, 1, 4);
    addEdge_dirigido(adjMatrix, 1, 5);
    addEdge_dirigido(adjMatrix, 1, 2);
    addEdge_dirigido(adjMatrix, 2, 3);
    addEdge_dirigido(adjMatrix, 5, 3);

    //saida: 4 3 2 0 1
    ordenacao_topologica(adjMatrix);
    return 0;
}