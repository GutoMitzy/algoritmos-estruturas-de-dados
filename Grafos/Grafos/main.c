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

// Busca de Vértices - Fila
void bfs_queue(int arr[V][V], int res[V], int vi) {
    int queue[100], vertexVisited[V] = {0};
    int pos1=0, pos2=0, curr, i;
    
    vertexVisited[vi]++;
    queue[pos2++] = vi; 
    
    while (pos1 < pos2) {
        curr = queue[pos1++];
        res[vi++] = curr;
        
        for(i=0; i<V; i++) {
            if (arr[curr][i] != -1 && !vertexVisited[i]) {
                vertexVisited[i] = 1;
                queue[pos2++] = i;
            }
        }
    }
    
    printf("Vertices (BFS):\n");
    for(i=0;i<V;i++) {
        printf("%d ", res[i]);
    }
    printf("\n\n");
}

// Busca de Vértices - Nível
void bfs_level(int arr[][V], int vi, int nivel[V]) {
    int i, j;
    for(i=0;i<V;i++) nivel[i] = -1;
    nivel[vi] = 0;
    int nivelAtual = 0;
    
    while(1) {
        int novo_nivel = 0;

        for(i=0; i<V; i++) {
            if(nivel[i] == nivelAtual) {
                for(j=0; j<V;j++) {
                   if(arr[i][j] != -1 && nivel[j] == -1) {
                       nivel[j] = nivelAtual + 1;
                       novo_nivel = 1;
                   } 
                }
            }
        }
        if(novo_nivel == 0) break;
        nivelAtual++;
    }
    
    printf("Níveis dos vértices:\n");
    for(i=0;i<V;i++) {
        printf("%d ", nivel[i]);
    }
    printf("\n\n");
}

//Verifica se é conexo
int conexo_bfs(int arr[][V]) {
    int conexo[V] = {0}, i, resultado=1;
    
    bfs_level(arr, 0, conexo);
    
    for(i=0; i<V;i++) {
        if(conexo[i] == -1) {
            resultado = 0;
        }
    }
    
    printf("É conexo? %d\n", resultado);
}

//Busca de Vértices - DFS
int vertex_dfs[V]={0}, curr_dfs=0;

void dfs_stack(int arr[V][V], int res[V], int vi) {
    int i;
    vertex_dfs[vi] = 1;
    res[curr_dfs++] = vi;
    
    for(i=0;i<V;i++) {
        if(arr[vi][i] && !vertex_dfs[i]) {
            dfs_stack(arr, res, i);
        }
    }
    
    if(vi == V-1){
        printf("Vertices (DFS):\n");
        for(i=0;i<V;i++) {
            printf("%d ", res[i]);
        }
        printf("\n\n");
    }
}

//Verifica se a árvore é cíclica
int encontra_ciclos(int arr[][V], int v, int pai[], int visitados[]) {
    int i;
    
    for(i=0;i<V;i++) {
        if(arr[v][i]!=-1) {
            if(!visitados[i]) {
                visitados[v]=1;
                pai[i] = v;
                if(encontra_ciclos(arr, i, pai, visitados)) {
                    return 1;
                } 
            } else {
                if(i!=pai[v]) {
                    return 1;
                }
            }
        }
    }
    
    return 0;
}

//Testa cada vértice
int ciclo_dfs(int arr[][V], int visitados[], int pai[]) {
    int i, resultado=0;
    
    for(i=0;i<V;i++) {
        if(encontra_ciclos(arr, i, pai, visitados)) {
            resultado = 1;
        }
    }
    printf("É Cíclico? %d\n", resultado);
}

//Custo da árvore geradora mínima - Prim
int arvore_prim(int arr[][V], int res[]) {
    int visitados[V] = {0}, arestas[V], i, j, u, soma=0, menor, index=0;
    
    for(i=0;i<V;i++) {
       arestas[i] = INT_MAX;
    }
    
    arestas[0] = 0;
    
    for(i=0;i<V;i++) {
        menor = INT_MAX;
        u = -1;
        
        for(j=0;j<V;j++) {
           if(!visitados[j] && arestas[j]<menor) {
               menor = arestas[j];
               u = j;
           } 
           
        }
        if(u==-1) break;
        
        visitados[u] = 1;
        soma+=arestas[u];
        res[index++] = u;
        
        for(j=0;j<V;j++) {
            if(arr[u][j]!=-1 && !visitados[j] && arr[u][j] < arestas[j]) {
                arestas[j] = arr[u][j];
            }
        }
    }
    
    printf("Custo Mínimo (PRIM): %d\n", soma);
    
    printf("AGM (PRIM):\n");
    for(i=0;i<V;i++) {
        printf("%d ", res[i]);
    }
    printf("\n\n");
}

//Árvore geradora mínima - Kruskal
int comparar(const void* a, const void* b) {
    return ((Aresta*)a)->peso - ((Aresta*)b)->peso;
}

int acha_pai(int pai_k[], int v) {
    if(pai_k[v] == v) {
        return v;
    }
    
    return pai_k[v] = acha_pai(pai_k, pai_k[v]);
}

void arvore_kruskal(int arr[][V], int pai_k[]) {
    Aresta arestas[V * V];
    int k = 0;
    int custo_total = 0;

    for (int i = 0; i < V; i++) {
        pai_k[i] = i;
    }
    
    printf("AGM (KRUSKAL):\n");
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
    //arestas[?] guarda TODAS as arestas, então ordenamos pra pegar as com menor custo
    qsort(arestas, k, sizeof(Aresta), comparar);

    for (int i = 0; i < k; i++) {
        int v1 = acha_pai(pai_k, arestas[i].u);
        int v2 = acha_pai(pai_k, arestas[i].v);

        if (v1 != v2) {
            printf("%d-%d ", arestas[i].u, arestas[i].v);
            custo_total += arestas[i].peso;
            pai_k[v1] = v2;
        }
    }
    printf("\n");
    
    printf("Custo mínimo (KRUSKAL): %d\n\n", custo_total);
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

//Algoritmo de Dijskra
int algoritmo_dijskra(int arr[][V], int src, int des, int distancias[]) {
    int visitados_dijskra[V]={0}, vertice_atual=src, i, menor, proximo, caminho[V];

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

//Algoritmo LCA - Floyd-Warshall
void algoritmo_floyd_warshall(int arr[][V], int u, int v) {
    int distancias_fw[V][V], i, j, k;
    
    for(i = 0; i < V; i++) {
        for(j = 0; j < V; j++) {
            if (i == j) {
                distancias_fw[i][j] = 0;
            } else if (arr[i][j] != -1) {
                distancias_fw[i][j] = arr[i][j];
            } else {
                distancias_fw[i][j] = INT_MAX;
            }
        }
    }
    
    for(k = 0; k < V; k++) { 
        for(i = 0; i < V; i++) {
            for(j = 0; j < V; j++) {
                if(distancias_fw[i][k] != INT_MAX && distancias_fw[k][j] != INT_MAX) {
                    if(distancias_fw[i][j] > distancias_fw[i][k] + distancias_fw[k][j]) {
                        distancias_fw[i][j] = distancias_fw[i][k] + distancias_fw[k][j];
                    }
                }
            }
        }
    }
    
    printf("Matriz de Distâncias de Vértices (FLOYD-WARSHALL):\n");
    for(i=0;i<V;i++) {
        for(j=0;j<V;j++) {
            if(distancias_fw[i][j]==INT_MAX) {
                printf("INF ");
            } else {
                printf("%d ", distancias_fw[i][j]);
            }
        }
        printf("\n");
    }
    
    printf("\n");
    if(distancias_fw[u][v]==INT_MAX) {
        printf("Vértice não alcançado!");
    } else {
        printf("Menor custo entre '%d' e '%d': %d.", u, v, distancias_fw[u][v]);
    }
    
    printf("\n\n");
    
}

//DFS do LCA
int vertex_dfs_lca[V]={0}, curr_dfs_lca=0;

void dfs_lca(int arr[][V], int res[], int vi, int v2) {
    int i;
    vertex_dfs_lca[vi] = 1;
    res[curr_dfs_lca++] = vi;
    
    for(i=0;i<V;i++) {
        if(vi == v2) break;
        if(arr[vi][i] && !vertex_dfs[i]) {
            dfs_lca(arr, res, i, v2);
        } 
    }
    
}

//LCA (Lowest Common Ancestor) - INCOMPLETO!
void algoritmo_lca(int arr[][V], int v1, int v2) {
    int caminho[V], i;
    
    dfs_lca(arr, caminho, v1, v2);
    
    for(i=0;i<V;i++) {
        printf("%d ", caminho[i]);
    }
}

int main(){
    int adjMatrix[V][V];

    init(adjMatrix);
    addEdge_nao_dirigido(adjMatrix, 0, 1, 2);
    addEdge_nao_dirigido(adjMatrix, 1, 2, 1);
    addEdge_nao_dirigido(adjMatrix, 0, 2, 1);
    addEdge_nao_dirigido(adjMatrix, 1, 3, 4);
    addEdge_nao_dirigido(adjMatrix, 2, 3, 1);
    addEdge_nao_dirigido(adjMatrix, 0, 3, 3);

    printAdjMatrix(adjMatrix);
    
    int *res = (int*)malloc(V*sizeof(int));
    int *res2 = (int*)malloc(V*sizeof(int));
    int *res3 = (int*)malloc(V*sizeof(int));
    int *res4 = (int*)malloc(V*sizeof(int));
    int *res5 = (int*)malloc(V*sizeof(int));
    int *res6 = (int*)malloc(V*sizeof(int));
    
    int visitados[V]={0}, pai[V]={0}, pai_k[V]={0}, valor_dijskra;
    
    //bfs_level(adjMatrix, 0, res);
    
    //bfs_queue(adjMatrix, res2, 0);
    
    //conexo_bfs(adjMatrix);
    //ciclo_dfs(adjMatrix, visitados, pai);
    
    //dfs_stack(adjMatrix, res3, 0);
    
    arvore_prim(adjMatrix, res4);
    
    //IMPLEMENTAR A ENTRADA DE UM VÉRTICE INICIAL
    //arvore_kruskal(adjMatrix, pai_k);
    
    //algoritmo_dijskra(adjMatrix, 0, 4, res5);
    
    //algoritmo_floyd_warshall(adjMatrix, 0, 3);
    //algoritmo_lca(adjMatrix, 4, 6); INCOMPLETO
    
    
    
    free(res);
    free(res2);
    free(res3);
    free(res4);
    free(res5);
    free(res6);
    return 0;
}
