#ifndef JOGO_H
#define JOGO_H

#define MAX_NOME 50
#define MAX_JOGADORES 20
#define MAX_PERSONAGENS 10


typedef struct {
    char nome[MAX_NOME];
    char objetivo[200];
    int assassino; // 1 se for assassino/mafioso, 0 se for inocente
} Personagem;


typedef struct {
    char nome[MAX_NOME];
    Personagem papel;
    int ativo; 
    int pontuacao;
    int protegido; 
    int indice; 
    int narrador;
} Jogador;


typedef struct {
    int total_jogadores;
    int qtd_assassinos;
    int qtd_detetives;
    int qtd_anjos;
    int qtd_aldeoes;
    int qtd_loucos;
    int qtd_cacadores;
   
} Configuracao;


void cadastrarJogadores(Jogador jogadores[], int *num_jogadores);
void sortearPersonagens(Jogador jogadores[], int num_jogadores, Configuracao config);
void exibirPapel(Jogador jogador);
void inicializarPersonagens(Personagem personagens[], int *num_personagens);
void faseNoturna(Jogador jogadores[], int num_jogadores);
void faseDiurna(Jogador jogadores[], int num_jogadores);
int verificarVitoria(Jogador jogadores[], int num_jogadores);
void exibirJogadoresAtivos(Jogador jogadores[], int num_jogadores);
int contarAssassinos(Jogador jogadores[], int num_jogadores);
int contarInocentes(Jogador jogadores[], int num_jogadores);
int lerNumero(const char *mensagem);
void narrarEventosNoite(Jogador jogadores[], int num_jogadores, int vitima, int protegido, int anjo_protegeu);
void sortearNarrador(Jogador jogadores[], int num_jogadores);
int lerNumeroSemPrompt();
void limparTela();
void pausar();

#endif
