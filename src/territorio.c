#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "territorio.h"

/* Inicializa territorios padrao (qtd deve ser <=5 em nosso contexto) */
void inicializarTerritorios(Territorio *mapa, int qtd) {
    const char *nomes[] = {"Siberia", "Brasil", "Egito", "Alaska", "India"};
    const char *cores[] = {"Preto", "Azul", "Verde", "Amarelo", "Vermelho"};
    const int tropas_iniciais[] = {3, 5, 2, 4, 3};
    for (int i = 0; i < qtd; i++) {
        strncpy(mapa[i].nome, nomes[i % 5], MAX_NOME);
        mapa[i].nome[MAX_NOME-1] = '\0';
        strncpy(mapa[i].cor, cores[i % 5], MAX_COR);
        mapa[i].cor[MAX_COR-1] = '\0';
        mapa[i].tropas = tropas_iniciais[i % 5];
    }
}

void exibirMapa(const Territorio *mapa, int qtd) {
    printf("\n===== MAPA ATUAL =====\n");
    for (int i = 0; i < qtd; i++) {
        printf("[%2d] %s - Cor: %s - Tropas: %d\n",
               i+1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

int contarTerritoriosPorCor(const Territorio *mapa, int qtd, const char *cor) {
    int cont = 0;
    for (int i = 0; i < qtd; i++) {
        if (strcmp(mapa[i].cor, cor) == 0) cont++;
    }
    return cont;
}

int contarTropasPorCor(const Territorio *mapa, int qtd, const char *cor) {
    int soma = 0;
    for (int i = 0; i < qtd; i++) {
        if (strcmp(mapa[i].cor, cor) == 0) soma += mapa[i].tropas;
    }
    return soma;
}

/* libera memoria dinamica alocada no main (mapa e missao) */
void liberarMemoria(Territorio *mapa, char *missao) {
    if (mapa) free(mapa);
    if (missao) free(missao);
}
