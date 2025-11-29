#ifndef MISSOES_H
#define MISSOES_H

#include "territorio.h"

/* Assinatura exigida */
void atribuirMissao(char* destino, char* missoes[], int totalMissoes);

/* Verifica se a missao (string) foi cumprida no mapa.
   A missao pode ter anexado no final "||PLAYER_COR:<cor>" para identificar o jogador.
   Retorna 1 se cumprida, 0 caso contrario. */
int verificarMissao(char* missao, Territorio* mapa, int tamanho);

/* exibe a missao (passagem por valor para string) */
void exibirMissao(const char* missao);

#endif /* MISSOES_H */
