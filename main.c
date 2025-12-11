#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "jogo.h"
#include "arquivos.h"

void configurarJogo(Configuracao *config, int num_jogadores) {
    int jogadores_ativos = num_jogadores - 1;
    
    config->total_jogadores = jogadores_ativos;  
    
    printf("\nCONFIGURACAO DO JOGO\n");
    printf("(Total de jogadores ATIVOS: %d - excluindo o narrador)\n\n", jogadores_ativos);
    
    do {
        printf("Quantos assassinos? ");
        config->qtd_assassinos = lerNumeroSemPrompt(); 
        if (config->qtd_assassinos < 1 || config->qtd_assassinos >= jogadores_ativos) {
            printf("Erro: Deve haver pelo menos 1 assassino e menos que o total de jogadores!\n");
        }
    } while (config->qtd_assassinos < 1 || config->qtd_assassinos >=jogadores_ativos);
    
     int restantes = jogadores_ativos - config->qtd_assassinos;
    
    do {
        printf("Quantos Detetives? (restam %d vagas): ", restantes); 
        config->qtd_detetives = lerNumeroSemPrompt(); 
        if (config->qtd_detetives < 0 || config->qtd_detetives > restantes) {  
            printf("Erro: Numero invalido!\n");
        }
    } while (config->qtd_detetives < 0 || config->qtd_detetives > restantes);
    
    restantes -= config->qtd_detetives; 
    
    do {
        printf("Quantos anjos? (restam %d vagas): ", restantes); 
        config->qtd_anjos = lerNumeroSemPrompt(); 
        if (config->qtd_anjos < 0 || config->qtd_anjos > restantes) { 
            printf("Erro: Numero invalido!\n");
        }
    } while (config->qtd_anjos < 0 || config->qtd_anjos > restantes);
    
    restantes -= config->qtd_anjos;  
    
    do {
        printf("Quantos cacadores? (restam %d vagas): ", restantes);  
        config->qtd_cacadores = lerNumeroSemPrompt(); 
        if (config->qtd_cacadores < 0 || config->qtd_cacadores > restantes) { 
            printf("Erro: Numero invalido!\n");
        }
    } while (config->qtd_cacadores < 0 || config->qtd_cacadores > restantes);
    
    restantes -= config->qtd_cacadores;  
    
    do {
        printf("Quantos loucos? (restam %d vagas): ", restantes); 
        config->qtd_loucos = lerNumeroSemPrompt(); 
        if (config->qtd_loucos < 0 || config->qtd_loucos > restantes) {  
            printf("Erro: Numero invalido!\n");
        }
    } while (config->qtd_loucos < 0 || config->qtd_loucos > restantes);
    
    restantes -= config->qtd_loucos;  
    
    config->qtd_aldeoes = restantes;  
    
    printf("\nConfiguracao definida: %d aldeoes completam o jogo.\n", config->qtd_aldeoes);
}

void exibirPontuacoes(Jogador jogadores[], int num_jogadores) {
    printf("\n\n=== PONTUACOES FINAIS ===\n\n");

    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].narrador == 1) {
        continue;
    }
        printf("%s (%s): %d pontos\n", 
               jogadores[i].nome, 
               jogadores[i].papel.nome, 
               jogadores[i].pontuacao);
    }
}

int main() {
    Jogador jogadores[MAX_JOGADORES];
    int num_jogadores = 0;
    Configuracao config;

    printf("\n");
   
    printf("\n####################################\n");
    printf("\nBEM VINDO AO JOGO CIDADE DORME\n");
    printf("\n####################################\n");

    cadastrarJogadores(jogadores, &num_jogadores);
    sortearNarrador(jogadores, num_jogadores);
    configurarJogo(&config, num_jogadores);
    sortearPersonagens(jogadores, num_jogadores, config);

    printf("\n\nOS PAPEIS SAO:\n");
    printf("   %d Assassino(s)\n", config.qtd_assassinos);
    printf("   %d Detetive(s)\n", config.qtd_detetives);
    printf("   %d Anjo(s)\n", config.qtd_anjos);
    printf("   %d Cacador(es)\n", config.qtd_cacadores);
    printf("   %d Louco(s)\n", config.qtd_loucos);
    printf("   %d Aldeao(es)\n", config.qtd_aldeoes);
    printf("\nCada jogador vera seu papel individualmente.\n");
    printf("IMPORTANTE: Nao deixe os outros jogadores verem!\n");
    pausar();

    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].narrador == 1) {
        continue;  
        }
    limparTela();
    exibirPapel(jogadores[i]);
    pausar();
    }

    limparTela();
    printf("\n========================================\n");
    printf("         O JOGO VAI COMECAR!\n");
    printf("========================================\n");
    printf("NARRADOR: Agora voce pode voltar a olhar!\n");
    printf("========================================\n\n");
        pausar();

    int rodada = 1;

    while (1) {
        limparTela();
        printf("            RODADA %d\n", rodada);
        pausar();

        faseNoturna(jogadores, num_jogadores);

        if (verificarVitoria(jogadores, num_jogadores)) {
            break;
        }

        faseDiurna(jogadores, num_jogadores);

        if (verificarVitoria(jogadores, num_jogadores)) {
            break;
        }

        rodada++;
    }

    exibirPontuacoes(jogadores, num_jogadores);
    salvarPontuacoes(jogadores, num_jogadores);

    printf("\n\nObrigado por jogar!\n\n");

    return 0;
}
