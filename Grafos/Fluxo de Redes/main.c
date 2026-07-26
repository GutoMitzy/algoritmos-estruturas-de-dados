#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

#define V 10

typedef struct {
    int u, v;
} Aresta;

void printAdjMatrix(int arr[][V]){
    int i, j;
    printf("Matriz de Adjacencia:\n");
    for(i = 0; i < V; i++){
        for(j = 0; j < V; j++){
            printf("%2d ", arr[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void arvore_prim(int arr[][V], int parent[]) {
    int visitados[V] = {0};
    int chave[V];
    int i, j;

    for(i = 0; i < V; i++) {
        chave[i] = INT_MAX;
        parent[i] = -1;
    }

    chave[0] = 0;
    for(i = 0; i < V - 1; i++) {
        int menor = INT_MAX;
        int u = -1;

        for(j = 0; j < V; j++) {
            if(!visitados[j] && chave[j] < menor) {
                menor = chave[j];
                u = j;
            }
        }

        if(u == -1) break;
        visitados[u] = 1;

        for(j = 0; j < V; j++) {
            if(u != j) {
                int peso = arr[u][j]; 
                if(!visitados[j] && peso < chave[j]) {
                    chave[j] = peso;
                    parent[j] = u;
                }
            }
        }
    }
}

int vertices_impares(int parent[], int impares[]) {
    int graus[V] = {0};
    int i, qtd = 0;

    for(i = 1; i < V; i++) {
        graus[i]++;
        graus[parent[i]]++;
    }

    for(i = 0; i < V; i++) {
        if(graus[i] % 2 != 0) {
            impares[qtd++] = i;
        }
    }
    return qtd;
}

int matching(int arr[][V], int impares[], int qtd_impares, Aresta match[]) {
    int usados[V] = {0};
    int i, j, qtd = 0;
    
    for(i = 0; i < qtd_impares; i++) {
        int u = impares[i];
        if(usados[u]) continue;

        int menor = INT_MAX;
        int melhor = -1;

        for(j = i + 1; j < qtd_impares; j++) {
            int v = impares[j];
            if(!usados[v]) {
                int peso = (arr[u][v] < arr[v][u]) ? arr[u][v] : arr[v][u];
                if(peso < menor) {
                    menor = peso;
                    melhor = v;
                }
            }
        }

        if(melhor != -1) {
            usados[u] = 1;
            usados[melhor] = 1;
            match[qtd].u = u;
            match[qtd].v = melhor;
            qtd++;
        }
    }
    return qtd;
}

void construir_multigrafo(int parent[], Aresta match[], int qtd_match, int multigrafo[][V]) {
    int i, j;
    for(i = 0; i < V; i++)
        for(j = 0; j < V; j++)
            multigrafo[i][j] = 0;

    for(i = 1; i < V; i++) {
        multigrafo[parent[i]][i]++;
        multigrafo[i][parent[i]]++;
    }

    for(i = 0; i < qtd_match; i++) {
        multigrafo[match[i].u][match[i].v]++;
        multigrafo[match[i].v][match[i].u]++;
    }
}

void ciclo_euleriano(int multigrafo[][V], int circuito[], int *tam) {
    int stack[100];
    int topo = 0;
    stack[topo] = 0;
    *tam = 0;

    while(topo >= 0) {
        int u = stack[topo];
        int encontrou = 0;
        int v;

        for(v = 0; v < V; v++) {
            if(multigrafo[u][v] > 0) {
                multigrafo[u][v]--;
                multigrafo[v][u]--;
                stack[++topo] = v;
                encontrou = 1;
                break;
            }
        }

        if(!encontrou) {
            circuito[(*tam)++] = u;
            topo--;
        }
    }
}

void ciclo_hamiltoniano(int arr[][V], int circuito[], int tam) {
    int visitado[V] = {0};
    int caminho[V + 1];
    int qtd_caminho = 0, i;

    for(i = tam - 1; i >= 0; i--) {
        int v = circuito[i];
        if(!visitado[v]) {
            visitado[v] = 1;
            caminho[qtd_caminho++] = v;
        }
    }
    
    caminho[qtd_caminho] = caminho[0];

    int custo_total = 0;
    for(i = 0; i < qtd_caminho; i++) {
        custo_total += arr[caminho[i]][caminho[i+1]];
    }

    printf("Resultado: %d e Ciclo ", custo_total);
    for(i = 0; i < qtd_caminho; i++) {
        printf("%d", caminho[i]);
        if(i < qtd_caminho - 1) printf("-");
    }
    printf("\n");
}

void algoritmo_christofides(int arr[][V]) {
    int parent[V];
    arvore_prim(arr, parent);

    int impares[V];
    int qtd_impares = vertices_impares(parent, impares);

    Aresta match[V];
    int qtd_match = matching(arr, impares, qtd_impares, match);

    int multigrafo[V][V];
    construir_multigrafo(parent, match, qtd_match, multigrafo);

    int circuito[100];
    int tam;

    ciclo_euleriano(multigrafo, circuito, &tam);
    ciclo_hamiltoniano(arr, circuito, tam);
}

int main() {
    int adjMatrix [V][V] = { 
        {0 , 18 , 61 , 74 , 20 , 99 , 31 , 18 , 28 , 92} ,
        {15 , 0 , 31 , 78 , 54 , 87 , 35 , 85 , 32 , 68} ,
        {38 , 82 , 0 , 49 , 82 , 70 , 62 , 10 , 46 , 77} ,
        {92 , 36 , 66 , 0 , 81 , 95 , 61 , 42 , 52 , 64} ,
        {44 , 73 , 32 , 14 , 0 , 70 , 49 , 49 , 25 , 97} ,
        {63 , 72 , 63 , 14 , 83 , 0 , 14 , 48 , 35 , 51} ,
        {18 , 37 , 11 , 17 , 42 , 14 , 0 , 33 , 13 , 63} ,
        {86 , 75 , 25 , 41 , 49 , 51 , 35 , 0 , 47 , 68} ,
        {56 , 60 , 16 , 71 , 78 , 10 , 38 , 41 , 0 , 36} ,
        {25 , 17 , 15 , 27 , 31 , 17 , 27 , 73 , 53 , 0}
    };
    
    algoritmo_christofides(adjMatrix);
    
    return 0;
}