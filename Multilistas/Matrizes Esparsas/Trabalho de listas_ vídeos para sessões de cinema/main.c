#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

#define N_SESSOES 2
#define N_CATEGORIAS 3

int CODIGO_VIDEO=0;

typedef struct Video {
    int codigo;
    struct Video *prox;
    char nome[50];
} Video;

typedef struct Categoria {
    struct Categoria *prox;
    struct Video *lista_videos;
    char nome[50];
} Categoria;

typedef struct Sessao {
    int codigo_video;
    char nome_video[50];
    struct Sessao *prox;
} Sessao;

void exibir_categorias(Categoria *lista) {
    int i = 1;
    Categoria *aux_cat = lista;

    while (aux_cat != NULL) {
        printf("%d. %s\n", i, aux_cat->nome);
        
        Video *aux_vid = aux_cat->lista_videos; 
        
        while (aux_vid != NULL) {
            printf("    -> %s (COD: %d)\n", aux_vid->nome, aux_vid->codigo);
            aux_vid = aux_vid->prox;
        }
        
        printf("\n");
        aux_cat = aux_cat->prox;
        i++;
    }
}

void exibir_cadastrados(Video **lista_videos) {
    int pos = 1, i;
    
    printf("Lista de Vídeos Cadastrados:\n");
    for(i=0; i<N_CATEGORIAS;i++) {
        Video *atual = lista_videos[i];
        
        while(atual != NULL) {
            printf("%d. %s\n", pos++, atual->nome);
            atual = atual->prox;
        }
    }
    
    printf("\n");
}

void exibe_sessao(Sessao *fila, int n) {
    printf("--- SESSAO %d\n", n);
    while (fila != NULL) {
        printf("COD: %d | %s\n", fila->codigo_video, fila->nome_video);
        fila = fila->prox;
    }
    printf("\n\n");
}

void insere_categoria(Categoria **lista, char nome[]) {
    Categoria *novo = (Categoria*)malloc(sizeof(Categoria));
    Categoria *aux = *lista;
    
    strcpy(novo->nome, nome);
    novo->prox = NULL;
    novo->lista_videos = NULL;
    
    if(aux == NULL) {
        *lista = novo;
    } else {
        while(aux-> prox != NULL) {
            aux = aux->prox;
        }
        
        aux->prox = novo;
    }
    
}

void remove_categoria(Categoria **lista, Video *vetor_videos[], char nome[]) {
    Categoria *anterior = NULL;
    Categoria *atual = *lista;
    int indice = 0;

    while (atual != NULL && strcmp(atual->nome, nome) != 0) {
        anterior = atual;
        atual = atual->prox;
        indice++;
    }

    if (atual == NULL) {
        printf("Categoria '%s' não encontrada.\n\n", nome);
        return;
    }

    Video *vid_atual = atual->lista_videos;
    while (vid_atual != NULL) {
        Video *temp = vid_atual;
        vid_atual = vid_atual->prox;
        free(temp);
    }

    for (int i = indice; i < N_CATEGORIAS - 1; i++) {
        vetor_videos[i] = vetor_videos[i + 1];
    }
    vetor_videos[N_CATEGORIAS - 1] = NULL;

    if (anterior == NULL) {
        *lista = atual->prox;
    } else {
        anterior->prox = atual->prox;
    }

    free(atual);
}

void insere_video(Video **videos, Categoria **categorias, char categoria[], char nome[]) {
    Video *novo = (Video*)malloc(sizeof(Video));
    Categoria *aux_cat = *categorias;
    
    int indice = 0, encontrada = 0;

    while (aux_cat != NULL) {
        if (strcmp(aux_cat->nome, categoria) == 0) {
            encontrada = 1;
            break; 
        }
        aux_cat = aux_cat->prox;
        indice++;
    }
    
    if (!encontrada) {
        printf("Categoria '%s' não encontrada para inserir o vídeo '%s'.\n\n", categoria, nome);
        return;
    }
    
    Video *aux_vid = videos[indice];
    
    strcpy(novo->nome, nome);
    novo->prox = NULL;
    novo->codigo = CODIGO_VIDEO++;
    
    if(videos[indice] == NULL) {
        videos[indice] = novo;
    } else {
        while(aux_vid->prox != NULL) {
            aux_vid = aux_vid->prox;
        }
        aux_vid->prox = novo;
    }
    
    aux_cat->lista_videos = videos[indice];
}

Video *busca_origem(Video **vetor_videos, int cod) {
    for (int i = 0; i < N_CATEGORIAS; i++) {
        Video *atual = vetor_videos[i];
        while (atual != NULL) {
            if (atual->codigo == cod) {
                return atual;
            }
            atual = atual->prox;
        }
    }
    return NULL;
}

void adiciona_sessao(Sessao **fila_sessao, Video **vetor_videos, int cod) {
    Video *origem = busca_origem(vetor_videos, cod);
    
    if (origem == NULL) {
        printf("Video %d não cadastrado.\n\n", cod);
        return;
    }

    Sessao *novo = (Sessao*)malloc(sizeof(Sessao));

    novo->codigo_video = origem->codigo;
    strcpy(novo->nome_video, origem->nome);
    novo->prox = NULL;

    if (*fila_sessao == NULL) {
        *fila_sessao = novo;
    } else {
        Sessao *aux = *fila_sessao;
        while (aux->prox != NULL) {
            aux = aux->prox;
        }
        aux->prox = novo;
    }
}

void remove_sessao(Sessao **sessao) {
    Sessao *atual = *sessao;
    Sessao *inicio = NULL;
    
    if (atual == NULL) {
        printf("Não há vídeos na Sessão.\n\n");
        return;
    }

    inicio = atual->prox;
    *sessao = inicio;
    free(atual);

}

void limpar_memoria(Categoria **lista_cat, Video *vetor_vid[], Sessao *vetor_ses[]) {

    for (int i = 0; i < N_SESSOES; i++) {
        Sessao *atual = vetor_ses[i];
        while (atual != NULL) {
            Sessao *temp = atual;
            atual = atual->prox;
            free(temp);
        }
        vetor_ses[i] = NULL;
    }


    for (int i = 0; i < N_CATEGORIAS; i++) {
        Video *atual = vetor_vid[i];
        while (atual != NULL) {
            Video *temp = atual;
            atual = atual->prox;
            free(temp);
        }
        vetor_vid[i] = NULL;
    }


    Categoria *cat_atual = *lista_cat;
    while (cat_atual != NULL) {
        Categoria *temp = cat_atual;
        cat_atual = cat_atual->prox;
        free(temp);
    }
    
    *lista_cat = NULL;

    printf("Memória totalmente liberada com sucesso!\n");
}

int main()
{
    Sessao *sessoes[N_SESSOES] = {NULL};
    Categoria *lista_categorias = NULL;
    Video *lista_videos[N_CATEGORIAS]={NULL};
    
    //Adicionar categorias
    insere_categoria(&lista_categorias, "Trailer");
    insere_categoria(&lista_categorias, "Propagandas");
    insere_categoria(&lista_categorias, "Quizzes");
    
    //Remove categoria
    
    
    //Adicionar vídeos
    insere_video(lista_videos, &lista_categorias, "Trailer", "A Odisseia");
    insere_video(lista_videos, &lista_categorias, "Trailer", "Homem-Aranha");
    insere_video(lista_videos, &lista_categorias, "Propagandas", "Coca-Cola");
    insere_video(lista_videos, &lista_categorias, "Quizzes", "Adivinhe o Personagem");
    
    //remove_categoria(&lista_categorias, lista_videos, "Quizzes");
    
    //Adiciona na SESSÃO - enfileirar
    adiciona_sessao(&sessoes[0], lista_videos, 0);
    adiciona_sessao(&sessoes[0], lista_videos, 2);
    adiciona_sessao(&sessoes[0], lista_videos, 3);
    
    adiciona_sessao(&sessoes[1], lista_videos, 1);
    adiciona_sessao(&sessoes[1], lista_videos, 2);
    
    //Remove da SESSÃO - desenfileirar
    remove_sessao(&sessoes[0]);
    
    //Mostrar listas
    //exibir_cadastrados(lista_videos);
    //exibir_categorias(lista_categorias);
    exibe_sessao(sessoes[0], 1);
    exibe_sessao(sessoes[1], 2);

    limpar_memoria(&lista_categorias, lista_videos, sessoes);
    return 0;
}