
#ifndef HASH_H
#define HASH_H

#define TAM_HASH 53
#define MAX_NOME 51

typedef struct HashNode {
    char nome[MAX_NOME];
    int indice;
    struct HashNode *proximo;
} HashNode;

typedef struct {
    HashNode *baldes[TAM_HASH];
} HashTable;

/* Inicializa a tabela hash */
void hash_init(HashTable *tabela);

/* Calcula a posicao utilizando djb2 */
unsigned int djb2(const char *s);

/* Retorna a posicao do nome na tabela */
int hash_position(const char *nome);

/* Insere uma cidade na tabela
   1 = sucesso
   0 = cidade duplicada
  -1 = erro de memoria */
int hash_insert(HashTable *tabela, const char *nome, int indice);

/* Busca uma cidade e retorna seu indice
   -1 = cidade nao encontrada */
int hash_search(const HashTable *tabela, const char *nome);

/* Libera a memoria da tabela */
void hash_destroy(HashTable *tabela);

#endif
