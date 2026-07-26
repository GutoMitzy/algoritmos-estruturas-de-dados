#include<stdio.h>
#include <stdlib.h>
#define V 11

//Inicia a matriz
void init(int arr[][V]){
    int i,j;
    for(i = 0; i < V; i++)
        for(j = 0; j < V; j++)
            arr[i][j] = 0;
}

//Adicionar vértice
void addEdge_nao_dirigido(int arr[][V], int src, int dest){
    arr[src][dest] = 1;
    arr[dest][src]= 1;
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

int nump=0;
void busca_profundidade(int arr[][V], int v, int visitados[], int pos_num[]) {
    int i;
    visitados[v] = 1;
    
    for(i=0;i<V;i++) {
        if(arr[v][i] && !visitados[i]) {
            busca_profundidade(arr, i, visitados, pos_num);
        }
    }
    
    pos_num[nump++] = v;
}

void dfs_conexo(int arr[][V], int pos_num[], int visitados[]) {
    int i;
    
    for(i=0;i<V;i++) {
        if(!visitados[i]) {
            busca_profundidade(arr, i, visitados, pos_num);
        }
    }
}

void dfs_transposto(int arr[][V], int v, int visitados[]) {
    int i;

    visitados[v] = 1;
    printf(" %d ", v);

    for(i = 0; i < V; i++) {
        if(arr[v][i] && !visitados[i]) {
            dfs_transposto(arr, i, visitados);
        }
    }
}

void fortemente_conexos(int arr[][V]) {
    int pos_num[V]={0}, visitados[V]={0}, i, j;
    nump=0;
    
    //Retorno em pos_num
    dfs_conexo(arr, pos_num, visitados);
    
    int arr_invertido[V][V];
    
    for(i=0;i<V;i++) {
        visitados[i]=0;
        for(j=0;j<V;j++) {
            arr_invertido[i][j] = arr[j][i];
        }
    }

    printf("Componentes fortemente conexos:\n");
    for(i=V-1;i>=0;i--) {
        if(!visitados[pos_num[i]]) {
            printf("-->");
            dfs_transposto(arr_invertido, pos_num[i], visitados);
            printf("\n");
        }
    }
    
}

int main(){
    int adjMatrix[V][V];
    int visitados[V]={0}, pai[V]={0};

    init(adjMatrix);
    addEdge_dirigido(adjMatrix, 0, 1);
    addEdge_dirigido(adjMatrix, 1, 2);
    addEdge_dirigido(adjMatrix, 2, 0);
    addEdge_dirigido(adjMatrix, 0, 6);
    addEdge_dirigido(adjMatrix, 2, 3);
    addEdge_dirigido(adjMatrix, 3, 2);
    addEdge_dirigido(adjMatrix, 3, 4);
    addEdge_dirigido(adjMatrix, 2, 5);
    addEdge_dirigido(adjMatrix, 4, 5);
    addEdge_dirigido(adjMatrix, 6, 5);
    addEdge_dirigido(adjMatrix, 4, 8);
    addEdge_dirigido(adjMatrix, 8, 5);
    addEdge_dirigido(adjMatrix, 9, 4);
    addEdge_dirigido(adjMatrix, 9, 8);
    addEdge_dirigido(adjMatrix, 8, 7);
    addEdge_dirigido(adjMatrix, 7, 9);
    addEdge_dirigido(adjMatrix, 7, 6);
    addEdge_dirigido(adjMatrix, 7, 10);
    addEdge_dirigido(adjMatrix, 6, 10);
    addEdge_dirigido(adjMatrix, 10, 6);
    printAdjMatrix(adjMatrix);
    
    //fortemente conexos: {0, 1, 2, 3}, {5}, {4, 7, 8, 9} e {6, 10}.
    fortemente_conexos(adjMatrix);

    return 0;
}
