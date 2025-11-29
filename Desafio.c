#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
// versão inicial - Desafio Nivel Novato

typedef struct {
    char nome[40];
    char cor[20];
    int tropas;
} Territorio;

void limparEntrada(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

int ehNumero(const char *str) {
    if (str[0] == '\0') return 0;
    for (int i = 0; str[i]; i++) {
        if (!isdigit(str[i])) return 0;
    }
    return 1;
}

void cadastrarTerritorios(Territorio *mapa, int qtd) {
    char buffer[32];

    printf("\n=== Cadastro dos Territorios ===\n");

    for (int i = 0; i < qtd; i++) {
        printf("\n--- Territorio %d ---\n", i + 1);

        printf("Nome do territorio: ");
        fgets(mapa[i].nome, sizeof(mapa[i].nome), stdin);
        limparEntrada(mapa[i].nome);

        printf("Cor do exercito: ");
        fgets(mapa[i].cor, sizeof(mapa[i].cor), stdin);
        limparEntrada(mapa[i].cor);

        while (1) {
            printf("Numero de tropas: ");
            fgets(buffer, sizeof(buffer), stdin);
            limparEntrada(buffer);

            if (ehNumero(buffer)) {
                mapa[i].tropas = atoi(buffer);
                break;
            }
            printf("Entrada invalida! Digite apenas numeros.\n");
        }
    }
}

void exibirMapa(Territorio *mapa, int qtd) {
    printf("\n===== MAPA ATUAL =====\n");
    for (int i = 0; i < qtd; i++) {
        printf("\nTerritorio %d:\n", i + 1);
        printf("Nome: %s\n", mapa[i].nome);
        printf("Cor do exercito: %s\n", mapa[i].cor);
        printf("Tropas: %d\n", mapa[i].tropas);
    }
}

void atacar(Territorio *atacante, Territorio *defensor) {
    int dadoA = rand() % 6 + 1;
    int dadoD = rand() % 6 + 1;

    printf("\n🎲 Dados:\n");
    printf("Atacante [%s]: %d\n", atacante->nome, dadoA);
    printf("Defensor [%s]: %d\n", defensor->nome, dadoD);

    if (dadoA >= dadoD) {
        printf("⚔ Atacante venceu! Defensor perde 1 tropa.\n");
        defensor->tropas--;

        if (defensor->tropas <= 0) {
            printf("🏳 Território conquistado!\n");
            strcpy(defensor->cor, atacante->cor);
            defensor->tropas = 1;  // ou defina quantas tropas entram
        }
    } else {
        printf("🛡 Defensor resistiu!\n");
    }
}

int main() {
    srand(time(NULL));

    int qtd = 5;  
    Territorio *mapa = calloc(qtd, sizeof(Territorio));

    cadastrarTerritorios(mapa, qtd);

    int atacante, defensor;
    char buffer[16];

    while (1) {
        exibirMapa(mapa, qtd);

        printf("\n=== Fase de Ataques ===\n");
        printf("Digite 0 para encerrar.\n");

        printf("Escolha territorio atacante (1-%d): ", qtd);
        fgets(buffer, sizeof(buffer), stdin);
        limparEntrada(buffer);
        if (!ehNumero(buffer)) continue;
        atacante = atoi(buffer);
        if (atacante == 0) break;
        if (atacante < 1 || atacante > qtd) continue;

        printf("Escolha territorio defensor (1-%d): ", qtd);
        fgets(buffer, sizeof(buffer), stdin);
        limparEntrada(buffer);
        if (!ehNumero(buffer)) continue;
        defensor = atoi(buffer);
        if (defensor < 1 || defensor > qtd) continue;

        if (atacante == defensor) {
            printf("Nao pode atacar o mesmo territorio!\n");
            continue;
        }

        atacar(&mapa[atacante - 1], &mapa[defensor - 1]);
    }

    free(mapa);
    return 0;
}
