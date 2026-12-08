#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo.h"

#define TAM_LINHA 256

int main(void) {
    Grafo grafo;
    char linha[TAM_LINHA];
    char comando[20];
    char nome1[MAX_NOME];
    char nome2[MAX_NOME];
    int km;
    int resultado;
    int continuar = 1;

    grafo_init(&grafo);

    while (continuar && fgets(linha, sizeof(linha), stdin) != NULL) {
        /* Leitura do comando */
        comando[0] = '\0';
        nome1[0] = '\0';
        nome2[0] = '\0';

        if (sscanf(linha, "%19s", comando) != 1)
            continue;

        if (strcmp(comando, "FIM") == 0) {
            continuar = 0;
        }

        else if (strcmp(comando, "CIDADE") == 0) {
            if (sscanf(linha, "%*s %50s", nome1) != 1) {
                printf("ERRO: comando invalido\n");
                continue;
            }

            resultado = grafo_add_cidade(&grafo, nome1);

            if (resultado == 0)
                printf("ERRO: cidade %s ja cadastrada\n", nome1);
            else if (resultado == -1)
                printf("ERRO: limite de cidades ou nome invalido\n");
            else if (resultado == -2)
                printf("ERRO: memoria insuficiente\n");
        }

        else if (strcmp(comando, "ESTRADA") == 0) {
            if (sscanf(linha, "%*s %50s %50s %d",
                       nome1, nome2, &km) != 3) {
                printf("ERRO: comando invalido\n");
                continue;
            }

            resultado = grafo_add_estrada(
                &grafo, nome1, nome2, km
            );

            if (resultado == -1) {
                if (hash_search(&grafo.tabela, nome1) == -1)
                    printf("ERRO: cidade %s nao encontrada\n", nome1);
                else
                    printf("ERRO: cidade %s nao encontrada\n", nome2);
            }
            else if (resultado == 0) {
                printf("ERRO: estrada invalida ou ja cadastrada\n");
            }
            else if (resultado == -2) {
                printf("ERRO: memoria insuficiente\n");
            }
        }

        else if (strcmp(comando, "HASH") == 0) {
            if (sscanf(linha, "%*s %50s", nome1) != 1) {
                printf("ERRO: comando invalido\n");
                continue;
            }

            resultado = hash_search(&grafo.tabela, nome1);

            printf("> HASH %s\n", nome1);

            if (resultado == -1)
                printf("ERRO: cidade %s nao encontrada\n", nome1);
            else
                printf("%s -> posicao %d\n",
                       nome1, hash_position(nome1));
        }

        else if (strcmp(comando, "VIZINHOS") == 0) {
            if (sscanf(linha, "%*s %50s", nome1) != 1) {
                printf("ERRO: comando invalido\n");
                continue;
            }

            printf("> VIZINHOS %s\n", nome1);

            if (grafo_vizinhos(&grafo, nome1) == -1)
                printf("ERRO: cidade %s nao encontrada\n", nome1);
        }

        else if (strcmp(comando, "ROTA") == 0) {
            if (sscanf(linha, "%*s %50s %50s",
                       nome1, nome2) != 2) {
                printf("ERRO: comando invalido\n");
                continue;
            }

            printf("> ROTA %s %s\n", nome1, nome2);

            if (hash_search(&grafo.tabela, nome1) == -1)
                printf("ERRO: cidade %s nao encontrada\n", nome1);
            else if (hash_search(&grafo.tabela, nome2) == -1)
                printf("ERRO: cidade %s nao encontrada\n", nome2);
            else
                grafo_rota(&grafo, nome1, nome2);
        }

        else if (strcmp(comando, "ALCANCE") == 0) {
            if (sscanf(linha, "%*s %50s", nome1) != 1) {
                printf("ERRO: comando invalido\n");
                continue;
            }

            printf("> ALCANCE %s\n", nome1);

            if (grafo_alcance(&grafo, nome1) == -1)
                printf("ERRO: cidade %s nao encontrada\n", nome1);
        }

        else if (strcmp(comando, "REGIOES") == 0) {
            printf("> REGIOES\n");
            grafo_regioes(&grafo);
        }

        else {
            printf("ERRO: comando desconhecido\n");
        }
    }

    grafo_destroy(&grafo);

    return 0;
}
