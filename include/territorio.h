#ifndef TERRITORIO_H
#define TERRITORIO_H

#define MAX_NOME 30
#define MAX_COR 10

typedef struct {
    char nome[MAX_NOME];
    char cor[MAX_COR];
    int tropas;
} Territorio;

/* inicializa automaticamente um conjunto de territorios (qtd)
   implementacao em src/territorio.c */
void inicializarTerritorios(Territorio *mapa, int qtd);

/* exibe o mapa */
void exibirMapa(const Territorio *mapa, int qtd);

/* contadores uteis */
int contarTerritoriosPorCor(const Territorio *mapa, int qtd, const char *cor);
int contarTropasPorCor(const Territorio *mapa, int qtd, const char *cor);

/* libera memoria especifica se necessario (declarado para API) */
void liberarMemoria(Territorio *mapa, char *missao);

#endif /* TERRITORIO_H */
