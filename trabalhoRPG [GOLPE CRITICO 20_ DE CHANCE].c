#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Struct Jogador
typedef struct {
    char nome[30];
    int pv;
    int ataque;
    int defesa;
    char classe[10];
} Jogador;

typedef struct {
    char nome[30];
    int pv;
    int ataque;
    int defesa;
} Monstro;

void criarPersonagem(Jogador *j);
void criarMonstro(Monstro *m);
void realizarBatalha(Jogador *jogador, Monstro *monstro);
int calcularDano(int ataque, int defesa);
void exibirResultado(Jogador *jogador, Monstro *monstro);

int main() {
    srand(time(NULL));
    int opcao = 0;
    Jogador jogador;
    Monstro monstro;

    puts("=== RPG BATTLE SIMULATOR ===");
    puts("1. Criar personagem e iniciar batalha");
    puts("2. Sair");
    printf("Escolha uma opcao: ");
    scanf("%d", &opcao);
    switch (opcao) {
        case 1:
            //FUNCAO DE CRIAR O BONECO
            criarPersonagem(&jogador);
            break;
        case 2:
            puts("Saindo...");
            return 1;
            break;
        default:
            puts("Entrada invalida");
            return 1;
    }
    criarMonstro(&monstro);
    realizarBatalha(&jogador, &monstro);
    exibirResultado(&jogador, &monstro);
}



//FUNCAO DE CRIAR O BONECO
void criarPersonagem(Jogador *j) {
    int escolha = 0;
    printf("Digite o nome do personagem (ate 30 caracteres): ");
    scanf("%s", j->nome);
    printf("Escolha a classe do personagem:\n1. Guerreiro\n2. Mago\n3. Arqueiro\nEscolha: ");
    scanf("%d", &escolha);
    switch (escolha) {
        case 1:
            j->pv = 100;
            j->ataque = 15;
            j->defesa = 10;
            strcpy(j->classe, "Guerreiro");
            break;
        case 2:
            j->pv = 80;
            j->ataque = 20;
            j->defesa = 5;
            strcpy(j->classe, "Mago");
            break;
        case 3:
            j->pv = 90;
            j->ataque = 18;
            j->defesa = 8;
            strcpy(j->classe, "Arqueiro");
            break;
    }
    printf("Voce escolheu: %s\nAtributos do personagem:\n- Nome: %s\n- Classe: %s\n- PV: %d\n- Ataque: %d\n"
           "- Defesa: %d\n",j->classe, j->nome,j->classe, j->pv, j->ataque, j->defesa);

}

//FUNCAO CRIAR MONSTRO
void criarMonstro(Monstro *m) {
    strcpy(m->nome, "Monstro");
    m->pv = rand() % 51 + 50;
    m->ataque = rand() % 11 + 10;
    m->defesa = rand() % 11 + 5;
    printf("Monstro gerado!\nAtributos do Monstro:\n- Nome: %s\n- PV: %d\n- Ataque: %d\n- Defesa: %d\n", m->nome,
        m->pv, m->ataque, m->defesa);
}

//IT's TIME TO D-D-D-D-DUEL
void realizarBatalha(Jogador *jogador, Monstro *monstro) {
    int turno = 1;
    puts("=== INICIO DA BATALHA ===");
    while (jogador->pv >= 0 && monstro->pv >=0){
        printf("Turno %d\n", turno++);
        if (turno % 2 == 0){
            int dano = calcularDano(jogador->ataque, monstro->defesa);
            printf("%s ataca %s!\n", jogador->nome, monstro->nome);
            printf("Dano causado %d\n", dano);
            monstro->pv -= dano;
            printf("PV do Monstro: %d\n\n", monstro->pv);
        }

        else {
            int dano = calcularDano(monstro->ataque, jogador->defesa);
            printf("%s ataca %s!\n", monstro->nome, jogador->nome);
            printf("Dano causado %d\n", dano);
            jogador->pv -= dano;
            printf("PV do Jogador: %d\n\n", jogador->pv);
        }

    }
}

int calcularDano(int ataque, int defesa){
    int dano = 0;
    if (rand() % 100 < 20) {
        puts("Acerto critico, o ataque é dobrado nesse turno!");
        return dano = ataque * 2 - defesa;
    }
    return dano = ataque - defesa;
}

void exibirResultado(Jogador *jogador, Monstro *monstro){
    if (jogador->pv > 0 && monstro->pv <= 0){
        printf("=== FIM DA BATALHA ===\nParabens! Voce derrotou o Monstro!\n");
    }
    if (jogador->pv <= 0 && monstro->pv > 0){
        printf("=== FIM DA BATALHA ===\nDerrota! o Monstro te derrotou!\n");
    }
}
