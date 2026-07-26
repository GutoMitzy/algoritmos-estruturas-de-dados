#include<stdio.h>
#include <stdlib.h>
#include <limits.h>
#define V 7

typedef struct {
    int u, v, peso;
} Aresta;

//Inicia a matriz
void init(int arr[][V]){
    int i,j;
    for(i = 0; i < V; i++)
        for(j = 0; j < V; j++)
            arr[i][j] = -1;
}

//Adicionar vértice
void addEdge(int arr[][V], int src, int dest, int peso){
    arr[src][dest] = peso;
    arr[dest][src]= peso;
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

void print_res(int res[], char text[]) {
    int i;
    printf("%s:\n", text);
    for(i=0;i<V;i++) {
        printf("%d ", res[i]);
    }
    printf("\n\n");
}

int comparar(const void* a, const void* b) {
    return ((Aresta*)a)->peso - ((Aresta*)b)->peso;
}

int acha_pai(int pai_k[], int v) {
    if(pai_k[v] == v) {
        return v;
    }
    
    return pai_k[v] = acha_pai(pai_k, pai_k[v]);
}

//Árvore geradora mínima - Kruskal
int arvore_kruskal(int arr[][V], int pai_k[]) {
    Aresta arestas[V * V];
    int k = 0;
    int custo_total = 0;

    for (int i = 0; i < V; i++) {
        pai_k[i] = i;
    }

    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            if (arr[i][j] != -1) {
                arestas[k].u = i;
                arestas[k].v = j;
                arestas[k].peso = arr[i][j];
                k++;
            }
        }
    }

    qsort(arestas, k, sizeof(Aresta), comparar);

    printf("Arestas que formam a AGM:\n");

    for (int i = 0; i < k; i++) {
        int v1 = acha_pai(pai_k, arestas[i].u);
        int v2 = acha_pai(pai_k, arestas[i].v);

        if (v1 != v2) {
            printf("%d-%d ", arestas[i].u, arestas[i].v);
            custo_total += arestas[i].peso;
            pai_k[v1] = v2;
        }
    }
    printf("\n\n");
    return custo_total;
}

int main(){
    int adjMatrix[V][V];

    init(adjMatrix);
    addEdge(adjMatrix, 0, 1, 1);
    addEdge(adjMatrix, 0, 4, 3);
    addEdge(adjMatrix, 0, 6, 2);
    addEdge(adjMatrix, 1, 2, 5);
    addEdge(adjMatrix, 1, 3, 2);
    addEdge(adjMatrix, 4, 6, 1);
    addEdge(adjMatrix, 5, 6, 5);
    addEdge(adjMatrix, 6, 2, 3);
    addEdge(adjMatrix, 5, 2, 2);
    
    printAdjMatrix(adjMatrix);
    
    int pai_k[V]={0};

    printf("Custo mínimo (árvore geradora de KRUSKAL): %d.\n", arvore_kruskal(adjMatrix, pai_k));
    
    return 0;
}
