#include <stdio.h>
#include <limits.h>

#define V 4 

void init(int arr[][V]){
    int i,j;
    for(i = 0; i < V; i++)
        for(j = 0; j < V; j++)
            arr[i][j] = -1;
}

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

void addEdge_nao_dirigido(int arr[][V], int src, int dest, int peso){
    arr[src][dest] = peso;
    arr[dest][src]= peso;
}

void imprimir_caminho(int proximo[V][V], int i, int j) {
    if (proximo[i][j] == -1) {
        printf("Sem caminho");
        return;
    }
    printf("%d", i);
    while (i != j) {
        i = proximo[i][j];
        printf(" -> %d", i);
    }
}

void algoritmo_floyd_warshall_completo(int arr[][V]) {
    int distancias_fw[V][V];
    int proximo[V][V];
    int i, j, k;

    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (i == j) {
                distancias_fw[i][j] = 0;
                proximo[i][j] = i;
            } else if (arr[i][j] != -1) {
                distancias_fw[i][j] = arr[i][j];
                proximo[i][j] = j;
            } else {
                distancias_fw[i][j] = INT_MAX;
                proximo[i][j] = -1;
            }
        }
    }

    for (k = 0; k < V; k++) {
        for (i = 0; i < V; i++) {
            for (j = 0; j < V; j++) {
                if (distancias_fw[i][k] != INT_MAX && distancias_fw[k][j] != INT_MAX) {
                    if (distancias_fw[i][j] > distancias_fw[i][k] + distancias_fw[k][j]) {
                        distancias_fw[i][j] = distancias_fw[i][k] + distancias_fw[k][j];
                        proximo[i][j] = proximo[i][k];
                    }
                }
            }
        }
    }

    printf("Caminho Percorrido p/ cada vértice e respectivo custo:\n\n");
    for (i = 0; i < V; i++) {
        for (j = i + 1; j < V; j++) {
            printf("-> De '%d' p/ '%d': ", i, j);
            if (distancias_fw[i][j] == INT_MAX) {
                printf("Custo Mínimo: INF | Caminho: Inexistente\n");
            } else {
                printf("Custo: %d | Caminho: [ ", distancias_fw[i][j]);
                imprimir_caminho(proximo, i, j);
                printf(" ]\n");
            }
        }
    }
}

int main() {
    int adjMatrix[V][V];

    init(adjMatrix);
    addEdge_nao_dirigido(adjMatrix, 0, 1, 2);
    addEdge_nao_dirigido(adjMatrix, 1, 2, 1);
    addEdge_nao_dirigido(adjMatrix, 0, 2, 1);
    addEdge_nao_dirigido(adjMatrix, 1, 3, 4);
    addEdge_nao_dirigido(adjMatrix, 2, 3, 1);
    addEdge_nao_dirigido(adjMatrix, 0, 3, 3);

    printAdjMatrix(adjMatrix);

    algoritmo_floyd_warshall_completo(adjMatrix);

    return 0;
}