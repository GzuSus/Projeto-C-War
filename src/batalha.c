#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "batalha.h"

/* Implementacao da regra solicitada:
   - rolar dados 1..6 para atacante e defensor
   - se atacante vence (>=): defensor troca de cor para a do atacante e recebe metade das tropas do atacante
     (metade = atacante->tropas / 2). O atacante perde essa metade (atacante->tropas -= metade).
   - se defensor vence: atacante perde 1 tropa (min 0)
*/
void atacar(Territorio *at, Territorio *def) {
    if (!at || !def) return;

    int dadoA = rand() % 6 + 1;
    int dadoD = rand() % 6 + 1;

    printf("\nRolando dados...\n");
    printf("Atacante [%s - Tropas: %d] -> %d\n", at->nome, at->tropas, dadoA);
    printf("Defensor  [%s - Tropas: %d] -> %d\n", def->nome, def->tropas, dadoD);

    if (dadoA >= dadoD) {
        /* atacante vence */
        int transferencia = at->tropas / 2; /* metade inteira */
        if (transferencia <= 0) transferencia = 1; /* garantir transferencia minima caso 1 tropa */
        printf("Atacante venceu! Transferindo %d tropas e mudando cor do defensor para %s.\n",
               transferencia, at->cor);

        /* atualiza defensor */
        strncpy(def->cor, at->cor, sizeof(def->cor));
        def->cor[sizeof(def->cor)-1] = '\0';
        def->tropas = transferencia;

        /* atualizar atacante */
        at->tropas -= transferencia;
        if (at->tropas < 0) at->tropas = 0;
    } else {
        /* defensor vence */
        printf("Defensor resistiu! Atacante perde 1 tropa.\n");
        if (at->tropas > 0) at->tropas -= 1;
    }
}

/* verifica se todas as cores sao iguais -> retorno 1 */
int verificarVitoriaGeral(const Territorio *mapa, int qtd) {
    if (!mapa || qtd <= 0) return 0;
    const char *ref = mapa[0].cor;
    for (int i = 1; i < qtd; i++) {
        if (strcmp(ref, mapa[i].cor) != 0) return 0;
    }
    printf("\nVITORIA GLOBAL! A cor %s conquistou todos os territorios!\n", ref);
    return 1;
}
