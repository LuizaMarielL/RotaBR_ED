
#ifndef GRAFO_H
#define GRAFO_H

#include "hash.h"

#define MAX_CIDADES 50

/* Representa uma estrada */
typedef struct Aresta {
    int destino;
    int distancia;
    struct Aresta *proxima;
} Aresta;

/* Representa uma cidade */
typedef struct {
    char nome[MAX_NOME];
    Aresta *adjacentes;
} Cidade;

/* Representa o mapa completo */
typedef struct {
    Cidade cidades[MAX_CIDADES];
    int quantidade;
    HashTable tabela;
} Grafo;

/* Inicializacao e cadastro */
void grafo_init(Grafo *grafo);
int grafo_add_cidade(Grafo *grafo, const char *nome);
int grafo_add_estrada(Grafo *grafo, const char *a,
                      const char *b, int km);

/* Consultas */
int grafo_vizinhos(const Grafo *grafo, const char *nome);
int grafo_alcance(const Grafo *grafo, const char *nome);
void grafo_regioes(const Grafo *grafo);
int grafo_rota(const Grafo *grafo, const char *origem,
               const char *destino);

/* Encerramento */
void grafo_destroy(Grafo *grafo);

#endif
