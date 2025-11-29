#include <stdio.h>
#include <string.h>

#define MAX_TERRITORIOS 5

// Definição da struct Territorio
typedef struct {
    char nome[40];
    char cor[20];
    int tropas;
} Territorio;

// Função para remover quebra de linha do fgets
void limparNovaLinha(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int main() {

    Territorio mapa[MAX_TERRITORIOS];

    printf("=== Cadastro Inicial dos Territorios ===\n");

    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        printf("\n--- Territorio %d ---\n", i + 1);

        // Leitura do nome
        printf("Nome do territorio: ");
        fgets(mapa[i].nome, sizeof(mapa[i].nome), stdin);
        limparNovaLinha(mapa[i].nome);

        // Leitura da cor do exercito
        printf("Cor do exercito: ");
        fgets(mapa[i].cor, sizeof(mapa[i].cor), stdin);
        limparNovaLinha(mapa[i].cor);

        // Leitura do numero de tropas
        printf("Numero de tropas: ");
        scanf("%d", &mapa[i].tropas);

        // Limpar buffer do teclado antes do próximo fgets
        getchar();
    }

    // Exibição do mapa
    printf("\n\n===== MAPA ATUAL =====\n");

    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        printf("\nTerritorio %d:\n", i + 1);
        printf("Nome: %s\n", mapa[i].nome);
        printf("Cor do Exercito: %s\n", mapa[i].cor);
        printf("Numero de Tropas: %d\n", mapa[i].tropas);
    }

    return 0;
}
