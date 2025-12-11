#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arquivos.h"

void carregarConfiguracao(Configuracao *config) {
    FILE *arquivo = fopen("config.txt", "r");

    if (arquivo == NULL) {

        printf("\nArquivo de configuracao não encontrado.\n Usando padrao.\n");
        config->total_jogadores = 5;
        config->qtd_assassinos = 1;
        config->qtd_detetives = 1;
        config->qtd_anjos = 1;
        config->qtd_aldeoes = 2;
        return;
    }

    fscanf(arquivo, "%d", &config->total_jogadores);
    fscanf(arquivo, "%d", &config->qtd_assassinos);
    fscanf(arquivo, "%d", &config->qtd_detetives);
    fscanf(arquivo, "%d", &config->qtd_anjos);
    fscanf(arquivo, "%d", &config->qtd_aldeoes);

    fclose(arquivo);
    printf("\nConfiguracao carregada do arquivo.\n");
}

void salvarConfiguracao(Configuracao config) {
    FILE *arquivo = fopen("config.txt", "w");

    if (arquivo == NULL) {
        printf("\nErro ao salvar configuracao!\n");
        return;
    }

    fprintf(arquivo, "%d\n", config.total_jogadores);
    fprintf(arquivo, "%d\n", config.qtd_assassinos);
    fprintf(arquivo, "%d\n", config.qtd_detetives);
    fprintf(arquivo, "%d\n", config.qtd_anjos);
    fprintf(arquivo, "%d\n", config.qtd_cacadores);  
    fprintf(arquivo, "%d\n", config.qtd_aldeoes);

    fclose(arquivo);
    printf("\nConfiguracao salva com sucesso!\n");
}

void salvarPontuacoes(Jogador jogadores[], int num_jogadores) {
    FILE *arquivo = fopen("pontuacoes.txt", "w");

    if (arquivo == NULL) {
        printf("\nErro ao salvar pontuacoess!\n");
        return;
    }

    fprintf(arquivo, "PONTUACOES FINAIS\n\n");

    for (int i = 0; i < num_jogadores; i++) {
         if (jogadores[i].narrador == 1) {
            continue;  
        }
        fprintf(arquivo, "%s (%s): %d pontos\n", 
                jogadores[i].nome, 
                jogadores[i].papel.nome, 
                jogadores[i].pontuacao);
    }

    fclose(arquivo);
    printf("\nPontuacoes salvas em pontuacoes.txt!\n");
}
