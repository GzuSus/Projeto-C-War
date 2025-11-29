#ifndef BATALHA_H
#define BATALHA_H

#include "territorio.h"

/* simula ataque entre dois territorios (ponteiros)
   comportamento:
     - rola dados (1..6)
     - se atacante vence (>=): defensor recebe a cor do atacante e metade das tropas do atacante
       (metade inteira). O atacante perde a metade transferida.
     - se atacante perde: atacante perde 1 tropa
*/
void atacar(Territorio *atacante, Territorio *defensor);

/* verifica se so existe uma cor no mapa -> vitoria global */
int verificarVitoriaGeral(const Territorio *mapa, int qtd);

#endif /* BATALHA_H */
