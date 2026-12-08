
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "grafo.h"

/* Estrutura auxiliar para ordenar cidades */
static void ordenar_indices(const Grafo *grafo, int indices[], int n) {
    int i, j, temp;

    for (i = 1; i < n; i++) {
        temp = indices[i];
        j = i - 1;

        while (j >= 0 &&
               strcmp(grafo->cidades[indices[j]].nome,
                      grafo->cidades[temp].nome) > 0) {
            indices[j + 1] = indices[j];
            j--;
        }

        indices[j + 1] = temp;
    }
}

/* Inicializa o grafo */
void grafo_init(Grafo *grafo) {
    int i;

    grafo->quantidade = 0;

    for (i = 0; i < MAX_CIDADES; i++) {
        grafo->cidades[i].adjacentes = NULL;
    }

    hash_init(&grafo->tabela);
}

/* Cadastra uma cidade */
int grafo_add_cidade(Grafo *grafo, const char *nome) {
    int indice;
    int resultado;

    if (strlen(nome) == 0 || strlen(nome) >= MAX_NOME)
        return -1;

    if (grafo->quantidade >= MAX_CIDADES)
        return -1;

    if (hash_search(&grafo->tabela, nome) != -1)
        return 0;

    indice = grafo->quantidade;

    resultado = hash_insert(&grafo->tabela, nome, indice);

    if (resultado != 1)
        return resultado;

    strcpy(grafo->cidades[indice].nome, nome);
    grafo->cidades[indice].adjacentes = NULL;

    grafo->quantidade++;

    return 1;
}


/* Cadastra uma estrada de mao dupla */
int grafo_add_estrada(Grafo *grafo, const char *a,
                      const char *b, int km) {
    int origem, destino;
    Aresta *atual;
    Aresta *nova1, *nova2;

    origem = hash_search(&grafo->tabela, a);
    destino = hash_search(&grafo->tabela, b);

    if (origem == -1 || destino == -1)
        return -1;

    if (km <= 0 || origem == destino)
        return 0;

    atual = grafo->cidades[origem].adjacentes;

    while (atual != NULL) {
        if (atual->destino == destino)
            return 0;

        atual = atual->proxima;
    }

    nova1 = (Aresta *)malloc(sizeof(Aresta));
    nova2 = (Aresta *)malloc(sizeof(Aresta));

    if (nova1 == NULL || nova2 == NULL) {
        free(nova1);
        free(nova2);
        return -2;
    }

    nova1->destino = destino;
    nova1->distancia = km;
    nova1->proxima = grafo->cidades[origem].adjacentes;

    nova2->destino = origem;
    nova2->distancia = km;
    nova2->proxima = grafo->cidades[destino].adjacentes;

    grafo->cidades[origem].adjacentes = nova1;
    grafo->cidades[destino].adjacentes = nova2;

    return 1;
}

/* Lista os vizinhos de uma cidade em ordem alfabetica */
int grafo_vizinhos(const Grafo *grafo, const char *nome) {
    int origem, indices[MAX_CIDADES];
    int n = 0, i;
    Aresta *atual;

    origem = hash_search(&grafo->tabela, nome);

    if (origem == -1)
        return -1;

    atual = grafo->cidades[origem].adjacentes;

    while (atual != NULL) {
        indices[n++] = atual->destino;
        atual = atual->proxima;
    }

    ordenar_indices(grafo, indices, n);

    for (i = 0; i < n; i++) {
        int destino = indices[i];
        Aresta *aresta = grafo->cidades[origem].adjacentes;

        while (aresta != NULL) {
            if (aresta->destino == destino) {
                printf("%s %d\n",
                       grafo->cidades[destino].nome,
                       aresta->distancia);
                break;
            }
            aresta = aresta->proxima;
        }
    }

    return 1;
}

/* Busca em largura - BFS */
int grafo_alcance(const Grafo *grafo, const char *nome) {
    int origem;
    int fila[MAX_CIDADES];
    int inicio = 0, fim = 0;
    int visitado[MAX_CIDADES] = {0};
    int indices[MAX_CIDADES];
    int n = 0, i;
    Aresta *atual;

    origem = hash_search(&grafo->tabela, nome);

    if (origem == -1)
        return -1;

    visitado[origem] = 1;
    fila[fim++] = origem;

    while (inicio < fim) {
        int atual_indice = fila[inicio++];

        atual = grafo->cidades[atual_indice].adjacentes;

        while (atual != NULL) {
            int vizinho = atual->destino;

            if (!visitado[vizinho]) {
                visitado[vizinho] = 1;
                fila[fim++] = vizinho;

                if (vizinho != origem)
                    indices[n++] = vizinho;
            }

            atual = atual->proxima;
        }
    }

    ordenar_indices(grafo, indices, n);

    for (i = 0; i < n; i++) {
        printf("%s", grafo->cidades[indices[i]].nome);

        if (i < n - 1)
            printf(" ");
    }

    printf("\n");

    return 1;
}

/* DFS recursiva para identificar regioes */
static void dfs(const Grafo *grafo, int indice,
                int visitado[], int regiao[], int *n) {
    Aresta *atual;

    visitado[indice] = 1;
    regiao[(*n)++] = indice;

    atual = grafo->cidades[indice].adjacentes;

    while (atual != NULL) {
        if (!visitado[atual->destino]) {
            dfs(grafo, atual->destino, visitado, regiao, n);
        }

        atual = atual->proxima;
    }
}

/* Identifica e imprime todas as regioes */
void grafo_regioes(const Grafo *grafo) {
    int visitado[MAX_CIDADES] = {0};
    int regioes[MAX_CIDADES][MAX_CIDADES];
    int tamanhos[MAX_CIDADES];
    int quantidade = 0;
    int i, j;

    for (i = 0; i < grafo->quantidade; i++) {
        if (!visitado[i]) {
            tamanhos[quantidade] = 0;

            dfs(grafo, i, visitado,
                regioes[quantidade], &tamanhos[quantidade]);

            ordenar_indices(grafo, regioes[quantidade],
                            tamanhos[quantidade]);

            quantidade++;
        }
    }

    /* Ordena as regioes pela primeira cidade */
    for (i = 0; i < quantidade - 1; i++) {
        for (j = i + 1; j < quantidade; j++) {
            if (strcmp(
                grafo->cidades[regioes[i][0]].nome,
                grafo->cidades[regioes[j][0]].nome
            ) > 0) {
                int temp[MAX_CIDADES];
                int tamanho_temp = tamanhos[i];

                memcpy(temp, regioes[i],
                       sizeof(int) * tamanhos[i]);

                memcpy(regioes[i], regioes[j],
                       sizeof(int) * tamanhos[j]);

                memcpy(regioes[j], temp,
                       sizeof(int) * tamanho_temp);

                tamanhos[i] = tamanhos[j];
                tamanhos[j] = tamanho_temp;
            }
        }
    }

    printf("%d regioes\n", quantidade);

    for (i = 0; i < quantidade; i++) {
        printf("Regiao %d:", i + 1);

        for (j = 0; j < tamanhos[i]; j++) {
            printf(" %s",
                   grafo->cidades[regioes[i][j]].nome);
        }

        printf("\n");
    }
}

/* Dijkstra - menor caminho entre duas cidades */
int grafo_rota(const Grafo *grafo, const char *origem_nome,
               const char *destino_nome) {
    int origem, destino;
    int distancia[MAX_CIDADES];
    int anterior[MAX_CIDADES];
    int visitado[MAX_CIDADES] = {0};
    int i, j, menor, atual;
    int caminho[MAX_CIDADES];
    int tamanho = 0;
    Aresta *aresta;

    origem = hash_search(&grafo->tabela, origem_nome);
    destino = hash_search(&grafo->tabela, destino_nome);

    if (origem == -1 || destino == -1)
        return -1;

    for (i = 0; i < grafo->quantidade; i++) {
        distancia[i] = INT_MAX;
        anterior[i] = -1;
    }

    distancia[origem] = 0;

    for (i = 0; i < grafo->quantidade; i++) {
        menor = INT_MAX;
        atual = -1;

        for (j = 0; j < grafo->quantidade; j++) {
            if (!visitado[j] && distancia[j] < menor) {
                menor = distancia[j];
                atual = j;
            }
        }

        if (atual == -1)
            break;

        if (atual == destino)
            break;

        visitado[atual] = 1;

        aresta = grafo->cidades[atual].adjacentes;

        while (aresta != NULL) {
            int v = aresta->destino;

            if (!visitado[v] &&
                distancia[atual] <= INT_MAX - aresta->distancia &&
                distancia[atual] + aresta->distancia < distancia[v]) {

                distancia[v] =
                    distancia[atual] + aresta->distancia;

                anterior[v] = atual;
            }

            aresta = aresta->proxima;
        }
    }

    if (distancia[destino] == INT_MAX) {
        printf("SEM ROTA\n");
        return 1;
    }

    /* Reconstrucao do caminho */
    atual = destino;

    while (atual != -1 && tamanho < MAX_CIDADES) {
        caminho[tamanho++] = atual;
        atual = anterior[atual];
    }

    for (i = tamanho - 1; i >= 0; i--) {
        printf("%s", grafo->cidades[caminho[i]].nome);

        if (i > 0)
            printf(" -> ");
    }

    printf(" (%d km)\n", distancia[destino]);

    return 1;
}

/* Libera a memoria do grafo e da tabela hash */
void grafo_destroy(Grafo *grafo) {
    int i;
    Aresta *atual;
    Aresta *temp;

    for (i = 0; i < grafo->quantidade; i++) {
        atual = grafo->cidades[i].adjacentes;

        while (atual != NULL) {
            temp = atual;
            atual = atual->proxima;
            free(temp);
        }

        grafo->cidades[i].adjacentes = NULL;
    }

    hash_destroy(&grafo->tabela);
    grafo->quantidade = 0;
}
