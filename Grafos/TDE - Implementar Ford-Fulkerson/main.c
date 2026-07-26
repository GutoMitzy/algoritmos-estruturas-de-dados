#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

#define V 6

//Inicia a matriz
void init(int arr[][V]){
    int i,j;
    for(i = 0; i < V; i++)
        for(j = 0; j < V; j++)
            arr[i][j] = 0;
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

int bfs_queue(int arr[V][V], int vi, int vf, int pai[V]) {
    int queue[100], visited[V] = {0};
    int pos1=0, pos2=0, curr, i;
    
    for(i=0;i<V;i++) {
        visited[i]=0;
    }
    
    pai[vi] = -1;
    visited[vi]++;
    queue[pos2++] = vi; 
    
    while (pos1 < pos2) {
        curr = queue[pos1++];
        
        for(i=0; i<V; i++) {
            if (arr[curr][i] && !visited[i]) {
                
                if(i==vf) {
                    pai[i] = curr;
                    return 1;
                }
                queue[pos2++] = i;
                pai[i] = curr;
                visited[i] = 1;
            }
        }
    }
    
    return 0;
}

void algoritmo_ford_fulkerson(int arr[][V], int src, int des) {
    int i, j, max_flow=0, u;
    int grafo_sec[V][V];

    for(i=0;i<V;i++) {
        for(j=0;j<V;j++) {
            grafo_sec[i][j] = arr[i][j];
        }
    }
    
    int pai[V];
    
    while(bfs_queue(grafo_sec, src, des, pai)) {
        int fluxo = INT_MAX;
        for(i=des; i!=src; i=pai[i]) {
            u = pai[i];
            if(grafo_sec[u][i] < fluxo) {
                fluxo = grafo_sec[u][i];
            }
        }
        
        for(i=des; i!= src; i=pai[i]) {
            u = pai[i];
            
            grafo_sec[u][i] -= fluxo;
            grafo_sec[i][u] += fluxo;
        }
        
        max_flow += fluxo;
    }
    
    printf("Fluxo Máximo da Rede: %d\n\n", max_flow);
}

int main()
{
    int adjMatrix[V][V];
    int visitados[V]={0}, pai[V]={0};

    init(adjMatrix);
    addEdge_dirigido(adjMatrix, 0, 1, 16);
    addEdge_dirigido(adjMatrix, 0, 2, 13);
    addEdge_dirigido(adjMatrix, 1, 2, 10);
    addEdge_dirigido(adjMatrix, 2, 1, 4);
    addEdge_dirigido(adjMatrix, 1, 3, 12);
    addEdge_dirigido(adjMatrix, 2, 4, 14);
    addEdge_dirigido(adjMatrix, 3, 2, 9);
    addEdge_dirigido(adjMatrix, 4, 3, 7);
    addEdge_dirigido(adjMatrix, 3, 5, 20);
    addEdge_dirigido(adjMatrix, 4, 5, 4);
    //expected: 23
    
    printAdjMatrix(adjMatrix);

    algoritmo_ford_fulkerson(adjMatrix, 0, 5);

    return 0;
}