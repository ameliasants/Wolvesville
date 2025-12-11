#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "jogo.h"

void limparTela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int lerNumero(const char *mensagem) {
    int numero;
    char buffer[100];
    
   
    int c;
    while ((c = getchar()) != '\n' && c != EOF && c != ' ');
    
    
    while (1) {
        printf("%s", mensagem);
        
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Erro na leitura! Tente novamente.\n");
            continue;
        }
        
        if (sscanf(buffer, "%d", &numero) == 1) {
            return numero;
        } else {
            printf("Entrada invalida! Digite apenas NUMEROS.\n\n");
        }
    }
}


int lerNumeroSemPrompt() {
    int numero;
    char buffer[100];
    
    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        
        if (sscanf(buffer, "%d", &numero) == 1) {
            return numero;
        } else {
            printf("\nEntrada invalida! Digite apenas NUMEROS.\n\n");
        }
    }
}


void pausar() {
    printf("\n\nPressione ENTER para continuar...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    getchar();
}


void inicializarPersonagens(Personagem personagens[], int *num_personagens) {
    int idx = 0;


    strcpy(personagens[idx].nome, "Assassino");
    strcpy(personagens[idx].objetivo, "Voce eh o Assassino! Seu objetivo e eliminar os jogadores sem ser descoberto.");
    personagens[idx].assassino = 1;
    idx++;


    strcpy(personagens[idx].nome, "Detetive");
    strcpy(personagens[idx].objetivo, "Voce eh o Detetive! A cada rodada, pode investigar um jogador. Seu objetivo e descobrir os assassinos.");
    personagens[idx].assassino = 0;
    idx++;


    strcpy(personagens[idx].nome, "Anjo");
    strcpy(personagens[idx].objetivo, "Voce eh o Anjo! Seu poder e proteger um jogador da morte. Use com sabedoria.");
    personagens[idx].assassino = 0;
    idx++;

    strcpy(personagens[idx].nome, "Cacador");
    strcpy(personagens[idx].objetivo, "Voce e o Cacador! Ao morrer, voce pode eliminar outro jogador.");
    personagens[idx].assassino = 0;
    idx++;

    strcpy(personagens[idx].nome, "Louco");
    strcpy(personagens[idx].objetivo, "Voce e o Louco! Seu objetivo e ser acusado e eliminado o mais rapido possivel.");
    personagens[idx].assassino = 0;
    idx++;

    strcpy(personagens[idx].nome, "Aldeao");
    strcpy(personagens[idx].objetivo, "Voce eh o Aldeao! Voce nao possui poderes especiais, sua forca esta na votacao e na argumentacao para descobrir os assassinos.");
    personagens[idx].assassino = 0;
    idx++;

    *num_personagens = idx;
}

void cadastrarJogadores(Jogador jogadores[], int *num_jogadores) {
    printf("CADASTRO DE JOGADORES\n\n");
    char buffer[100];
    do {
       *num_jogadores = lerNumero("Quantos jogadores vao participar? (minimo 4): ");

        if (*num_jogadores < 4) {
            printf("\nErro: O jogo precisa de pelo menos 4 jogadores!\n\n");
        }
    } while (*num_jogadores < 4);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    printf("\n");

    for (int i = 0; i < *num_jogadores; i++) {
        printf("Digite o nome do jogador %d: ", i + 1);
        
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            buffer[strcspn(buffer, "\n")] = 0;
            strcpy(jogadores[i].nome, buffer);
        }
        jogadores[i].ativo = 1;
        jogadores[i].pontuacao = 0;
        jogadores[i].protegido = 0;
        jogadores[i].indice = i;
    }

    printf("\nJogadores cadastrados com sucesso!\n");
}
void sortearNarrador(Jogador jogadores[], int num_jogadores) {
    srand(time(NULL));
    int indiceNarrador = rand() % num_jogadores;
    

    for (int i = 0; i < num_jogadores; i++) {
        jogadores[i].narrador = (i == indiceNarrador) ? 1 : 0;
    }
    
    printf("\n========================================\n");
    printf("   NARRADOR SORTEADO!\n");
    printf("========================================\n");
    printf("   %s sera o narrador desta partida!\n", jogadores[indiceNarrador].nome);
    printf("========================================\n\n");
    
    printf("O narrador NAO joga, apenas conduz o jogo.\n");
    printf("Durante a noite, apenas o narrador pode ver a tela.\n");
    printf("Durante o dia, o narrador narra o que aconteceu.\n\n");
    
    pausar();
}

void sortearPersonagens(Jogador jogadores[], int num_jogadores, Configuracao config) {

    Personagem personagens[MAX_PERSONAGENS];
    int num_personagens;
    inicializarPersonagens(personagens, &num_personagens);

    int papeis[MAX_JOGADORES]; // 0=assassino, 1=detetive, 2=anjo, 3= cacador, 4= louco, 5= aldeao
    int idx = 0;

    for (int i = 0; i < config.qtd_assassinos; i++) {
        papeis[idx++] = 0;
    }

    for (int i = 0; i < config.qtd_detetives; i++) {
        papeis[idx++] = 1;
    }

    for (int i = 0; i < config.qtd_anjos; i++) {
        papeis[idx++] = 2;
    }

    for (int i = 0; i < config.qtd_cacadores; i++) {
        papeis[idx++] = 3;
    }
    for(int i = 0; i<config.qtd_loucos; i++){
        papeis[idx++] = 4;
    }
    for (int i = 0; i < config.qtd_aldeoes; i++) {
        papeis[idx++] = 5;
    }

    srand(time(NULL));
    for (int i = 0; i < config.total_jogadores; i++) {
        int j = rand() % config.total_jogadores;
        int temp = papeis[i];
        papeis[i] = papeis[j];
        papeis[j] = temp;
    }
    int idx_papel = 0;
    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].narrador == 1) {
         
            jogadores[i].ativo = 0; 
            continue;
        }
        
        jogadores[i].papel = personagens[papeis[idx_papel++]];
        jogadores[i].ativo = 1;
        jogadores[i].protegido = 0;
        jogadores[i].pontuacao = 0;
    }

    printf("\nPersonagens sorteados com sucesso!\n");
}

void exibirPapel(Jogador jogador) {
    limparTela();

    printf("PAPEL DO JOGADOR: %s\n", jogador.nome);
    printf("PERSONAGEM: %s\n\n", jogador.papel.nome);
    printf("%s\n", jogador.papel.objetivo);

    pausar();
}

void exibirJogadoresAtivos(Jogador jogadores[], int num_jogadores) {
    printf("\nJOGADORES ATIVOS\n");
    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].ativo) {
            printf("%d. %s\n", i + 1, jogadores[i].nome);
        }
    }
    printf("\n");
}

int contarAssassinos(Jogador jogadores[], int num_jogadores) {
    int count = 0;
    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].ativo && jogadores[i].papel.assassino) {
            count++;
        }
    }
    return count;
}

int contarInocentes(Jogador jogadores[], int num_jogadores) {
    int count = 0;
    for (int i = 0; i < num_jogadores; i++) {
        if (strcmp(jogadores[i].papel.nome, "Louco") == 0) {
                continue; 
        }
        if (jogadores[i].ativo && !jogadores[i].papel.assassino) {
            count++;
        }
    }
    return count;
}

void narrarEventosNoite(Jogador jogadores[], int num_jogadores, int vitima, int protegido, int anjo_protegeu) {
  
    char nomeNarrador[MAX_NOME];
    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].narrador == 1) {
            strcpy(nomeNarrador, jogadores[i].nome);
            break;
        }
    }
    
    limparTela();
    printf("\n========================================\n");
    printf("   NARRADOR: %s\n", nomeNarrador);
    printf("========================================\n\n");
    
    printf("TODOS OS JOGADORES DEVEM FECHAR OS OLHOS!\n");
    printf("Apenas o NARRADOR pode olhar a tela.\n\n");
    
    pausar();
    
    limparTela();
    printf("\n========================================\n");
    printf("   RELATORIO DA NOITE\n");
    printf("========================================\n\n");

    if (anjo_protegeu) {
        printf(">> Durante a noite, o ANJO protegeu alguem.\n\n");
    }

    if (vitima != -1 && protegido != vitima) {
        printf(">> %s foi ELIMINADO durante a noite!\n", jogadores[vitima].nome);
    } else if (vitima == -1) {
        printf(">> Ninguem foi eliminado durante a noite.\n");
    } else {
        printf(">> Ninguem foi eliminado durante a noite.\n");
    }
    
    printf("\n========================================\n");
    printf("NARRADOR: Leia isso em voz alta!\n");
    printf("Depois, peca para todos abrirem os olhos.\n");
    printf("========================================\n\n");
    
    pausar();
}

void faseNoturna(Jogador jogadores[], int num_jogadores) {
    limparTela();

    printf("  A CIDADE DORME...\n");

    pausar();

    for (int i = 0; i < num_jogadores; i++) {
        jogadores[i].protegido = 0;
    }

    int vitima = -1;
    int anjo_protegeu = 0;
    int protegido = -1;

    limparTela();

    printf("  ASSASSINOS, ACORDEM...\n");


    exibirJogadoresAtivos(jogadores, num_jogadores);


 
    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].ativo && strcmp(jogadores[i].papel.nome, "Assassino") == 0) {
            int escolha;
            do {
                escolha = lerNumero("Assassino, escolha quem eliminar (digite o numero): ");
                escolha--; 
                
             
                if (escolha < 0 || escolha >= num_jogadores || 
                    !jogadores[escolha].ativo || 
                    jogadores[escolha].narrador == 1) {  
                    printf("Escolha invalida! Tente novamente.\n");
                } else if (escolha == i) {
                    printf("Voce nao pode se eliminar! Escolha novamente.\n");
                } else {
                    vitima = escolha;
                    printf("\n%s foi marcado para eliminacao.\n", jogadores[escolha].nome);
                    break;
                }
            } while (1);
            break;
        }
    }

    pausar();
    limparTela();
    int tem_anjo = 0;
    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].ativo && strcmp(jogadores[i].papel.nome, "Anjo") == 0) {
            tem_anjo = 1;
            break;
        }
    }
    if (tem_anjo) {
    limparTela();
    printf("\n   ANJO, ACORDE!\n\n");
    exibirJogadoresAtivos(jogadores, num_jogadores);

    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].ativo && strcmp(jogadores[i].papel.nome, "Anjo") == 0) {
            int escolha;
            do {
                escolha = lerNumero("Anjo, escolha quem proteger (digite o numero): ");  
                escolha--;  

                if (escolha < 0 || escolha >= num_jogadores || 
                    !jogadores[escolha].ativo || 
                    jogadores[escolha].narrador == 1) { 
                    printf("Escolha invalida! Tente novamente.\n");
                } else if (escolha == i) {
                    printf("Anjos nao podem se proteger, apenas outras pessoas.\n");  
                } else {
                    jogadores[escolha].protegido = 1;
                    protegido = escolha;        
                    anjo_protegeu = 1;
                    printf("\n%s foi protegido pelo Anjo!\n", jogadores[escolha].nome);  
                    break;
                }
            } while (1);
            break;
         }
    }
        pausar();
}


    int tem_detetive = 0;
    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].ativo && strcmp(jogadores[i].papel.nome, "Detetive") == 0) {
            tem_detetive = 1;
            break;
        }
    }

if (tem_detetive) { 
    limparTela();
    printf("\n   DETETIVE, ACORDE!\n\n");
    exibirJogadoresAtivos(jogadores, num_jogadores);
    
    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].ativo && strcmp(jogadores[i].papel.nome, "Detetive") == 0) {
            int escolha;
            do {
                escolha = lerNumero("Detetive, escolha quem investigar (digite o numero): ");
                escolha--;

                if (escolha < 0 || escolha >= num_jogadores || 
                    !jogadores[escolha].ativo || 
                    jogadores[escolha].narrador == 1) {
                    printf("Escolha invalida! Tente novamente.\n");
                } else if (escolha == i) {
                    printf("Voce nao pode investigar a si mesmo! Escolha outro jogador.\n");
                } else {
                    if (jogadores[escolha].papel.assassino) {
                        printf("\nInvestigacao: %s eh CULPADO!\n", jogadores[escolha].nome);
                    } else {
                        printf("\nInvestigacao: %s eh INOCENTE!\n", jogadores[escolha].nome);
                    }
                    pausar();
                    break;
                }
            } while (1);
            break;
        }
    }
    
    pausar();
}


    pausar();


    if (vitima != -1 && jogadores[vitima].protegido == 0) {
        jogadores[vitima].ativo = 0;
    }
    narrarEventosNoite(jogadores, num_jogadores, vitima, protegido, anjo_protegeu);
}


void faseDiurna(Jogador jogadores[], int num_jogadores) {
    limparTela();
    
    printf("  A CIDADE ACORDA...\n");
 


    int houve_morte = 0;
    for (int i = 0; i < num_jogadores; i++) {
            if (!jogadores[i].ativo && jogadores[i].protegido == 0 && jogadores[i].narrador == 0) {  

            int foi_eliminado_agora = 1;
            if (foi_eliminado_agora) {
                printf("Durante a noite, %s foi eliminado!\n\n", jogadores[i].nome);
                houve_morte = 1;
                break;
            }
        }
    }
    

    if (!houve_morte) {
        printf("Ninguem foi eliminado durante a noite!\n\n");
    }

    pausar();

    limparTela();
  
    printf("  HORA DA VOTACAO\n");
  

    exibirJogadoresAtivos(jogadores, num_jogadores);

    int votos[MAX_JOGADORES] = {0};

   for (int i = 0; i < num_jogadores; i++) {
    if (jogadores[i].ativo && jogadores[i].narrador == 0) {  
        limparTela();  
        
        printf("\n========================================\n");
        printf("   VOTO DE: %s\n", jogadores[i].nome);  
        printf("========================================\n\n");
        
        exibirJogadoresAtivos(jogadores, num_jogadores);
        
        int voto;
        do {
            voto = lerNumero("Digite o numero do jogador que deseja eliminar: ");
            voto--;
            
            
            if (voto < 0 || voto >= num_jogadores || 
                !jogadores[voto].ativo || 
                jogadores[voto].narrador == 1) { 
                printf("Escolha invalida! Tente novamente.\n");
            } else if (voto == i) {
                printf("Voce nao pode votar em si mesmo!\n");
            } else {
                votos[voto]++; 
                printf("\nVoto registrado em %s!\n", jogadores[voto].nome);
                break;
            }
        } while (1);
        
        pausar(); 
    }
}


    printf("\nRESULTADO DA VOTACAO \n");
    int max_votos = 0;
    int eliminado = -1;

    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].ativo && votos[i] > 0) {
            printf("%s recebeu %d voto(s)\n", jogadores[i].nome, votos[i]);
            if (votos[i] > max_votos) {
                max_votos = votos[i];
                eliminado = i;
            }
        }
    }

    
    if (eliminado != -1) {
        jogadores[eliminado].ativo = 0;
        printf("\n%s foi eliminado pela votacao!\n", jogadores[eliminado].nome);
        printf("Ele era: %s\n", jogadores[eliminado].papel.nome);
    }

    if (strcmp(jogadores[eliminado].papel.nome, "Louco") == 0) {
            printf("\n============================================\n");
            printf(" O LOUCO VENCEU O JOGO!\n");
            printf("============================================\n\n");
            printf("%s era o Louco e conseguiu seu objetivo:\n", jogadores[eliminado].nome);
            printf("Ser eliminado pela votacao!\n\n");
            printf("VITORIA DO LOUCO!\n");
    }

    if (strcmp(jogadores[eliminado].papel.nome, "Cacador") == 0) {
            printf("\n PODER DO CACADOR ATIVADO!\n");
            printf("O Cacador pode levar alguem junto!\n\n");
            
            exibirJogadoresAtivos(jogadores, num_jogadores);
            
            int alvo;
            do {
                int alvo = lerNumero("\nCacador, escolha quem eliminar (digite o numero): ");
                alvo--;
                
                if (alvo < 0 || alvo >= num_jogadores || !jogadores[alvo].ativo || alvo == eliminado) {
                    printf("Escolha invalida! Tente novamente.\n");
                } else {
                    jogadores[alvo].ativo = 0;
                    printf("\n%s foi eliminado pelo Cacador!\n", jogadores[alvo].nome);
                    printf("Papel: %s\n", jogadores[alvo].papel.nome);
                    break;
                }
            } while (1);
        }
    for (int i = 0; i < num_jogadores; i++) {
        if (jogadores[i].ativo && strcmp(jogadores[i].papel.nome, "Aldeao") == 0) {
            jogadores[i].pontuacao += 1;
        }
    }

    pausar();
}

int verificarVitoria(Jogador jogadores[], int num_jogadores) {
    int assassinos_vivos = contarAssassinos(jogadores, num_jogadores);
    int inocentes_vivos = contarInocentes(jogadores, num_jogadores);


    if (assassinos_vivos == 0) {
        
        limparTela();
      
        printf("  OS INOCENTES VENCERAM!\n");


   
        for (int i = 0; i < num_jogadores; i++) {
            if (!jogadores[i].papel.assassino) {
                if (strcmp(jogadores[i].papel.nome, "Louco") == 0) {
                    continue;  // Louco perdeu (não conseguiu ser votado)
                }
            jogadores[i].pontuacao += 3;
            }
        }

        return 1; 
    }

    if (assassinos_vivos >= inocentes_vivos) {
   
        limparTela();
       
        printf("  OS ASSASSINOS VENCERAM!\n");
        

        for (int i = 0; i < num_jogadores; i++) {
            if (jogadores[i].papel.assassino) {
                jogadores[i].pontuacao += 3;
            }
        }

        return 1; 
    }

    return 0; 
}
