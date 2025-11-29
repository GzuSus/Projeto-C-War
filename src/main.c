#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#include "territorio.h"
#include "batalha.h"
#include "missoes.h"

#define QTD_TERRITORIOS 5
#define MAX_MISS 128
#define TOTAL_MISSOES 5

/* ler linha segura */
void lerLinha(char *buf, int tam) {
    if (!fgets(buf, tam, stdin)) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

/* valida se string e numero positivo */
int ehNumero(const char *s) {
    if (!s || !*s) return 0;
    for (int i = 0; s[i]; i++) if (!isdigit((unsigned char)s[i])) return 0;
    return 1;
}

int main(void) {
    srand((unsigned int) time(NULL));

    /* vetor de missoes (templates) - minimo 5 */
    char *missoes[TOTAL_MISSOES] = {
        "Conquistar 3 territorios",
        "Destruir o exercito Verde",
        "Conquistar 2 territorios seguidos",
        "Eliminar todas as tropas da cor Vermelho",
        "Conquistar 4 territorios"
    };

    /* alocar mapa dinamico */
    Territorio *mapa = (Territorio*) calloc(QTD_TERRITORIOS, sizeof(Territorio));
    if (!mapa) {
        perror("calloc");
        return 1;
    }

    inicializarTerritorios(mapa, QTD_TERRITORIOS);

    printf("\nBem-vindo ao WAR - Nivel Mestre (versao final)\n");
    exibirMapa(mapa, QTD_TERRITORIOS);

    /* ler cor do jogador */
    char corJogador[MAX_COR];
    printf("\nDigite sua cor (ex: Azul, Verde, Vermelho): ");
    lerLinha(corJogador, sizeof(corJogador));

    /* alocar dinamicamente a string de missao para o jogador */
    char *missaoJog = (char*) malloc(MAX_MISS);
    if (!missaoJog) {
        perror("malloc missao");
        liberarMemoria(mapa, NULL);
        return 1;
    }

    /* atribuir missao e anexar marcador com a cor do jogador para verificacao */
    atribuirMissao(missaoJog, missoes, TOTAL_MISSOES);
    /* anexar marcador para identificar a cor do jogador durante a verificacao */
    strncat(missaoJog, "||PLAYER_COR:", MAX_MISS - strlen(missaoJog) - 1);
    strncat(missaoJog, corJogador, MAX_MISS - strlen(missaoJog) - 1);

    printf("\nSua missao (anotada):\n");
    exibirMissao(missaoJog); /* passagem por valor para exibicao */

    /* loop principal com menu */
    char buffer[32];
    while (1) {
        exibirMapa(mapa, QTD_TERRITORIOS);
        printf("\n--- MENU ---\n1 - Atacar\n2 - Verificar Missao\n0 - Sair\nEscolha: ");
        lerLinha(buffer, sizeof(buffer));
        if (!ehNumero(buffer)) {
            printf("Entrada invalida.\n");
            continue;
        }
        int opc = atoi(buffer);
        if (opc == 0) {
            printf("Saindo...\n");
            break;
        } else if (opc == 1) {
            /* escolher atacante: deve ser um territorio da cor do jogador */
            printf("Escolha territorio atacante (1-%d) - deve ser da cor %s: ", QTD_TERRITORIOS, corJogador);
            lerLinha(buffer, sizeof(buffer));
            if (!ehNumero(buffer)) { printf("Entrada invalida.\n"); continue; }
            int atk = atoi(buffer);
            if (atk < 1 || atk > QTD_TERRITORIOS) { printf("Indice fora do intervalo.\n"); continue; }
            if (strcmp(mapa[atk-1].cor, corJogador) != 0) { printf("Erro: territorio escolhido nao pertence ao seu exercito.\n"); continue; }
            if (mapa[atk-1].tropas <= 0) { printf("Erro: territorio sem tropas.\n"); continue; }

            /* escolher defensor: deve ser diferente e pode ser qualquer cor (inimigo) */
            printf("Escolha territorio defensor (1-%d): ", QTD_TERRITORIOS);
            lerLinha(buffer, sizeof(buffer));
            if (!ehNumero(buffer)) { printf("Entrada invalida.\n"); continue; }
            int def = atoi(buffer);
            if (def < 1 || def > QTD_TERRITORIOS) { printf("Indice fora do intervalo.\n"); continue; }
            if (def == atk) { printf("Erro: nao e possivel atacar o mesmo territorio.\n"); continue; }
            if (strcmp(mapa[def-1].cor, corJogador) == 0) { printf("Erro: so e possivel atacar territorios inimigos.\n"); continue; }

            /* executar ataque */
            atacar(&mapa[atk-1], &mapa[def-1]);

            /* apos ataque, verificar vitoria global */
            if (verificarVitoriaGeral(mapa, QTD_TERRITORIOS)) break;

            /* opcional: verificar missao silenciosamente - se cumprida, informar e encerrar */
            if (verificarMissao(missaoJog, mapa, QTD_TERRITORIOS)) {
                printf("\nParabens! Voce cumpriu sua missao e venceu o jogo.\n");
                break;
            }

        } else if (opc == 2) {
            /* verificar missao e mostrar resultado */
            if (verificarMissao(missaoJog, mapa, QTD_TERRITORIOS)) {
                printf("\nParabens! Voce cumpriu sua missao e venceu o jogo.\n");
                break;
            } else {
                printf("\nContinue jogando para concluir a missao.\n");
            }
        } else {
            printf("Opcao invalida.\n");
        }
    }

    /* liberar toda memoria dinamica */
    liberarMemoria(mapa, missaoJog);

    return 0;
}
