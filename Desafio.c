#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_TERRITORIOS 5

typedef struct {
    char nome[40];
    char cor[20];
    int tropas;
} Territorio;

// Remove \n inserido pelo fgets
void limparEntrada(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

// Verifica se a string é um número inteiro válido
int ehNumeroInteiro(const char *str) {
    // Se string vazia → inválido
    if (str[0] == '\0')
        return 0;

    // Permitir possível sinal no início (+ ou -)
    int i = 0;
    if (str[0] == '-' || str[0] == '+') {
        if (str[1] == '\0') return 0;  
        i = 1;
    }

    // Cada caractere tem que ser dígito
    for (; str[i] != '\0'; i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    Territorio mapa[MAX_TERRITORIOS];
    char buffer[32]; // maior, para segurança

    printf(">>> VERSAO NOVA CARREGADA <<<\n");
    printf("=== Cadastro Inicial dos Territorios ===\n");

    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        printf("\n--- Territorio %d ---\n", i + 1);

        // LER NOME
        printf("Nome do territorio: ");
        fgets(mapa[i].nome, sizeof(mapa[i].nome), stdin);
        limparEntrada(mapa[i].nome);

        // LER COR
        printf("Cor do exercito: ");
        fgets(mapa[i].cor, sizeof(mapa[i].cor), stdin);
        limparEntrada(mapa[i].cor);

        // LER TROPAS (com validação)
        while (1) {
            printf("Numero de tropas: ");
            fgets(buffer, sizeof(buffer), stdin);
            limparEntrada(buffer);

            if (ehNumeroInteiro(buffer)) {
                mapa[i].tropas = atoi(buffer);
                if (mapa[i].tropas >= 0) break; // número válido
            }

            printf("⚠ Entrada inválida! Digite apenas números inteiros positivos.\n");
        }
    }

    // EXIBIÇÃO
    printf("\n===== MAPA ATUAL =====\n");

    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        printf("\nTerritorio %d:\n", i + 1);
        printf("Nome: %s\n", mapa[i].nome);
        printf("Cor do Exercito: %s\n", mapa[i].cor);
        printf("Numero de Tropas: %d\n", mapa[i].tropas);
    }

    return 0;
}
