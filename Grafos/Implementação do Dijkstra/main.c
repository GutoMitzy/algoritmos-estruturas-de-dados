#include<stdio.h>
#include <stdlib.h>
#include <limits.h>
#define V 8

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

void print_caminho_geral(int caminho[], int distancias[]) {
    int i, j, topo, atual, pilha[V];
    
    for(i = 0; i < V; i++) {
        topo = 0;
        atual = i;

       
        if (distancias[i] == INT_MAX) {
            printf("Vértice %d: Não Alcançável!\n", i);
            continue;
        }
        
        printf("Caminho p/ '%d':       ", i);
        
        while(atual != -1) {
            pilha[topo++] = atual;
            atual = caminho[atual];
        }
        
        for(j = topo - 1; j >= 0; j--) {
            printf("%d", pilha[j]);
            if(j > 0) printf(" --> ");
        }
        printf("\n");
    }
    printf("\n");
}

void print_caminho_destino(int caminho[], int des) {
    int i, topo=0, atual=des, pilha[V];
    
    while(atual != -1) {
        pilha[topo++] = atual;
        atual = caminho[atual];
    }
    
    for(i=topo-1;i>=0;i--) {
        printf("%d", pilha[i]);
        if(i>0) printf(" --> ");
    }
    printf("\n\n");
}

int algoritmo_dijskra(int arr[][V], int src, int des, int distancias[]) {
    int visitados_dijskra[V]={0}, vertice_atual=src, i, menor, proximo, caminho[V];

    //o caminho mais curto sequencialmente p/ cada vertice

    visitados_dijskra[src]=1;
    
    for(i=0;i<V;i++) {
        distancias[i] = INT_MAX;
    }
        
    distancias[src] = 0;
    caminho[src] = -1;
        
    while(proximo!=-1) {
        for(i=0;i<V;i++) {
            if(arr[vertice_atual][i] != -1 && !visitados_dijskra[i]) {
                int soma_distancia = arr[vertice_atual][i] + distancias[vertice_atual];
                    
                if(soma_distancia < distancias[i]) {
                    distancias[i] = soma_distancia;
                    caminho[i] = vertice_atual;
                }
            }
        }
        
        menor = INT_MAX;
        proximo = -1;
        
        for(i=0; i<V; i++) {
            if(!visitados_dijskra[i] && distancias[i] < menor) {
                menor = distancias[i];
                proximo = i;
            }
        }
        
        
        if(proximo == -1) break;
        
        vertice_atual = proximo;
        visitados_dijskra[vertice_atual]=1;
        
    }
 
    printf("Distâncias partindo de '%d' (DIJSKRA):\n", src);
    for(i=0;i<V;i++) {
        printf("   -> Até o vértice '%d': %d\n", i, distancias[i]);
    }
    
    printf("\nMenor custo entre '%d' e '%d' (DIJSKRA): %d.\n\n", src, des, distancias[des]);
    
    printf("Caminho mínimo para cada vértice partindo do inicial '%d':\n", src);
    print_caminho_geral(caminho, distancias);
    
    printf("Caminho mínimo para o destino partindo do inicial:\n");
    print_caminho_destino(caminho, des);
    
}

int main(){
    int adjMatrix[V][V];

    init(adjMatrix);
    addEdge(adjMatrix, 0, 1, 9);
    addEdge(adjMatrix, 0, 3, 8);
    addEdge(adjMatrix, 1, 3, 3);
    addEdge(adjMatrix, 1, 2, 9);
    addEdge(adjMatrix, 2, 4, 8);
    addEdge(adjMatrix, 2, 6, 9);
    addEdge(adjMatrix, 2, 5, 1);
    addEdge(adjMatrix, 3, 5, 5);
    addEdge(adjMatrix, 5, 6, 3);
    addEdge(adjMatrix, 4, 6, 3);
    addEdge(adjMatrix, 6, 7, 9);
    
    printAdjMatrix(adjMatrix);
    
    int *res = (int*)malloc(V*sizeof(int));
    
    int valor_dijskra;

    algoritmo_dijskra(adjMatrix, 2, 4, res);
    
    free(res);
    return 0;
}
