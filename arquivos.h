#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "jogo.h"


void carregarConfiguracao(Configuracao *config);
void salvarConfiguracao(Configuracao config);
void salvarPontuacoes(Jogador jogadores[], int num_jogadores);

#endif
