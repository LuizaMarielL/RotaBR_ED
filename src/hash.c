
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"

/* Inicializa todas as posicoes da tabela */
void hash_init(HashTable *tabela) {
    int i;

    for (i = 0; i < TAM_HASH; i++) {
        tabela->baldes[i] = NULL;
    }
}

/* Funcao hash djb2 definida no enunciado */
unsigned int djb2(const char *s) {
    unsigned int h = 5381;

    while (*s) {
        h = h * 33 + (unsigned char)*s++;
    }

    return h;
}

/* Calcula a posicao na tabela */
int hash_position(const char *nome) {
    return (int)(djb2(nome) % TAM_HASH);
}

/* Insere uma cidade usando encadeamento separado */
int hash_insert(HashTable *tabela, const char *nome, int indice) {
    unsigned int posicao;
    HashNode *atual;
    HashNode *novo;

    posicao = djb2(nome) % TAM_HASH;

    /* Verifica se o nome ja existe nesse balde */
    atual = tabela->baldes[posicao];

    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0) {
            return 0;
        }

        atual = atual->proximo;
    }

    /* Cria um novo elemento */
    novo = (HashNode *)malloc(sizeof(HashNode));

    if (novo == NULL) {
        return -1;
    }

    strcpy(novo->nome, nome);
    novo->indice = indice;

    /* Insere no inicio da lista encadeada */
    novo->proximo = tabela->baldes[posicao];
    tabela->baldes[posicao] = novo;

    return 1;
}

/* Busca uma cidade pelo nome */
int hash_search(const HashTable *tabela, const char *nome) {
    unsigned int posicao;
    HashNode *atual;

    posicao = djb2(nome) % TAM_HASH;
    atual = tabela->baldes[posicao];

    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0) {
            return atual->indice;
        }

        atual = atual->proximo;
    }

    return -1;
}

/* Libera todos os nos da tabela */
void hash_destroy(HashTable *tabela) {
    int i;
    HashNode *atual;
    HashNode *temp;

    for (i = 0; i < TAM_HASH; i++) {
        atual = tabela->baldes[i];

        while (atual != NULL) {
            temp = atual;
            atual = atual->proximo;
            free(temp);
        }

        tabela->baldes[i] = NULL;
    }
}
