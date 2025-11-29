#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "missoes.h"
#include "territorio.h"

/* atribui uma missao aleatoria (copia com strcpy para destino) */
void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    if (!destino || !missoes || totalMissoes <= 0) return;
    int idx = rand() % totalMissoes;
    strcpy(destino, missoes[idx]);
}

/* exibe missao (passagem por valor de string) */
void exibirMissao(const char* missao) {
    if (!missao) return;
    printf("Missao: %s\n", missao);
}

/* Helper: extrai parte antes de "||" se houver e copia em base (assume base com espaco suficiente) */
/* Retorna ponteiro para a parte base dentro 'buffer' e preenche playerCor se presente */
static void splitMissao(const char *missao, char *base, char *playerCor) {
    base[0] = '\0';
    playerCor[0] = '\0';
    if (!missao) return;
    const char *sep = strstr(missao, "||PLAYER_COR:");
    if (sep) {
        size_t len = sep - missao;
        strncpy(base, missao, len);
        base[len] = '\0';
        strncpy(playerCor, sep + strlen("||PLAYER_COR:"), 19);
        playerCor[19] = '\0';
    } else {
        strncpy(base, missao, 119);
        base[119] = '\0';
    }
}

/* verifica a missao com logica simples */
int verificarMissao(char* missao, Territorio* mapa, int tamanho) {
    if (!missao || !mapa || tamanho <= 0) return 0;

    char base[128];
    char playerCor[20];
    splitMissao(missao, base, playerCor);

    /* Caso base contenha "Conquistar X territorios" */
    if (strncmp(base, "Conquistar ", 11) == 0) {
        int x = 0;
        /* tentar ler numero apos "Conquistar " */
        if (sscanf(base + 11, "%d", &x) == 1 && x > 0) {
            /* precisa do playerCor para saber de quem contamos territorios */
            if (playerCor[0] == '\0') return 0;
            int cont = contarTerritoriosPorCor(mapa, tamanho, playerCor);
            if (cont >= x) {
                printf("\nMISSAO CUMPRIDA: %s (voce possui %d territorios)\n", base, cont);
                return 1;
            } else {
                printf("\nMissao NAO cumprida: %s\nVoce possui %d; faltam %d\n", base, cont, x - cont);
                return 0;
            }
        }
    }

    /* Missao: Conquistar 2 territorios seguidos (consecutivos em indices) */
    if (strcmp(base, "Conquistar 2 territorios seguidos") == 0) {
        if (playerCor[0] == '\0') return 0;
        for (int i = 0; i < tamanho - 1; i++) {
            if (strcmp(mapa[i].cor, playerCor) == 0 && strcmp(mapa[i+1].cor, playerCor) == 0) {
                printf("\nMISSAO CUMPRIDA: %s (territorios consecutivos encontrados)\n", base);
                return 1;
            }
        }
        printf("\nMissao NAO cumprida: %s\n", base);
        return 0;
    }

    /* Missao: Destruir o exercito de uma cor especifica (ex: 'Destruir o exercito Verde') */
    if (strncmp(base, "Destruir o exercito ", 20) == 0) {
        const char *alvo = base + 20;
        int tropas = contarTropasPorCor(mapa, tamanho, alvo);
        if (tropas == 0) {
            printf("\nMISSAO CUMPRIDA: %s (tropas restantes da cor %s = 0)\n", base, alvo);
            return 1;
        } else {
            printf("\nMissao NAO cumprida: %s\nTropas restantes da cor %s: %d\n", base, alvo, tropas);
            return 0;
        }
    }

    /* Missao: eliminar todas as tropas da cor X (mesma logica) */
    if (strncmp(base, "Eliminar todas as tropas da cor ", 33) == 0) {
        const char *alvo = base + 33;
        int tropas = contarTropasPorCor(mapa, tamanho, alvo);
        if (tropas == 0) {
            printf("\nMISSAO CUMPRIDA: %s\n", base);
            return 1;
        } else {
            printf("\nMissao NAO cumprida: %s\nTropas restantes da cor %s: %d\n", base, alvo, tropas);
            return 0;
        }
    }

    /* padrao: se nao reconhece, retorna 0 */
    printf("\nMissao desconhecida: %s\n", base);
    return 0;
}
