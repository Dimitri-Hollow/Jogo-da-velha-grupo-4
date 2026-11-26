
#include <stdio.h>
#include <stdlib.h>

#define VAZIO ' '
#define HUMANO 'X'
#define COMPUTADOR 'O'

int historico_pos[9];
char historico_jogador[9];
int total_jogadas = 0;


void limpar_tabuleiro(char t[3][3]) {
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            t[i][j] = VAZIO;
        }
    }
}

void mostrar_tabuleiro(char t[3][3]) {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" ");
        for (int j = 0; j < 3; j++) {
            if (t[i][j] == VAZIO){
                printf("%d", i * 3 + j + 1);
            }
            else{
                printf("%c", t[i][j]);
            }
            if (j < 2){ 
                printf(" | ");
            }
        }
        printf("\n");
        if (i < 2){ 
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

void jogar(char t[3][3], int pos, char jogador) {
    t[pos / 3][pos % 3] = jogador;
    historico_pos[total_jogadas] = pos;
    historico_jogador[total_jogadas] = jogador;
    total_jogadas++;
}

int casa_livre(char t[3][3], int pos) {
    return t[pos / 3][pos % 3] == VAZIO;
}


int venceu(char t[3][3], char j) {
    for (int i = 0; i < 3; i++) {
        if (t[i][0] == j && t[i][1] == j && t[i][2] == j){ /* linha */
            return 1;
        } 
        if (t[0][i] == j && t[1][i] == j && t[2][i] == j){   /* coluna */
            return 1;
        } 
    }
    if (t[0][0] == j && t[1][1] == j && t[2][2] == j){ /* diagonal */
        return 1;
    }     
    if (t[0][2] == j && t[1][1] == j && t[2][0] == j){ /* diagonal */
        return 1;
    }     
    return 0;
}


int tabuleiro_cheio(char t[3][3]) {
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            if (t[i][j] == VAZIO){ 
                return 0;
            }
        }
    }
    return 1;
}


int minimax(char t[3][3], int vez_do_computador, int profundidade) {
    if (venceu(t, COMPUTADOR)){ 
        return 10 - profundidade;
    }
    if (venceu(t, HUMANO)){ 
        return profundidade - 10;
    }
    if (tabuleiro_cheio(t)){ 
        return 0;
    }

    int melhor;
    if (vez_do_computador) 
        melhor = -100;  /* computador quer a maior nota */
    else 
        melhor = 100;   /* humano quer a menor nota */

    for (int pos = 0; pos < 9; pos++) {
        if (!casa_livre(t, pos)){ 
            continue;
        }
        /* testa a jogada */
        char jogador = vez_do_computador ? COMPUTADOR : HUMANO;
        t[pos / 3][pos % 3] = jogador;
        int nota = minimax(t, !vez_do_computador, profundidade + 1);
        t[pos / 3][pos % 3] = VAZIO; /* desfaz a jogada */

        if (vez_do_computador && nota > melhor){ 
            melhor = nota;
        }
        if (!vez_do_computador && nota < melhor){ 
            melhor = nota;
        }
    }
    return melhor;
}


int escolher_jogada_computador(char t[3][3]) {
    int melhor_pos = -1;
    int melhor_nota = -100;

    for (int pos = 0; pos < 9; pos++) {
        if (!casa_livre(t, pos)){ 
            continue;
        }
        t[pos / 3][pos % 3] = COMPUTADOR;      /* testa */
        int nota = minimax(t, 0, 1);           /* agora é a vez do humano */
        t[pos / 3][pos % 3] = VAZIO;           /* desfaz */

        if (nota > melhor_nota) {
            melhor_nota = nota;
            melhor_pos = pos;
        }
    }
    return melhor_pos;
}


int ler_jogada_humano(char t[3][3]) {
    int numero;
    while (1) {
        printf("Sua jogada (1 a 9): ");
        int lidos = scanf("%d", &numero);
        if (lidos == EOF){ 
            exit(0); /* entrada terminou: encerra o programa */
        }
        if (lidos != 1) {
            /* o usuário digitou letra: limpa a entrada e tenta de novo */
            while (getchar() != '\n');
            printf("Digite apenas um número!\n");
            continue;
        }
        if (numero < 1 || numero > 9) {
            printf("Número fora do tabuleiro. Escolha de 1 a 9.\n");
            continue;
        }
        if (!casa_livre(t, numero - 1)) {
            printf("Essa casa já está ocupada. Escolha outra.\n");
            continue;
        }
        return numero - 1;
    }
}

int perguntar_quem_comeca(void) {
    int opcao;
    while (1) {
        printf("Quem começa?\n");
        printf("1 - Eu (jogador)\n");
        printf("2 - Computador\n");
        printf("Opção: ");
        int lidos = scanf("%d", &opcao);
        if (lidos == EOF){ 
            exit(0);
        }
        if (lidos != 1) {
            while (getchar() != '\n');
            printf("Opção inválida.\n\n");
            continue;
        }
        if (opcao == 1){ 
            return 1;
        }
        if (opcao == 2){ 
            return 0;
        }
        printf("Opção inválida.\n\n");
    }
}

int perguntar_sim_nao(const char *pergunta) {
    char resp;
    while (1) {
        printf("%s (s/n): ", pergunta);
        if (scanf(" %c", &resp) == EOF){ 
            exit(0);
        }
        if (resp == 's' || resp == 'S'){ 
            return 1;
            if (resp == 'n' || resp == 'N') {
                return 0;
            }
        }
        printf("Responda com s ou n.\n");
    }
}


void mostrar_replay(void) {
    char t[3][3];
    limpar_tabuleiro(t);

    printf("\n===== REPLAY DA ÚLTIMA PARTIDA =====\n");
    printf("Tabuleiro inicial:");
    mostrar_tabuleiro(t);

    for (int i = 0; i < total_jogadas; i++) {
        t[historico_pos[i] / 3][historico_pos[i] % 3] = historico_jogador[i];
        printf("Jogada %d: %s jogou na posição %d",
               i + 1,
               historico_jogador[i] == HUMANO ? "Você (X)" : "Computador (O)",
               historico_pos[i] + 1);
        mostrar_tabuleiro(t);
    }
    printf("===== FIM DO REPLAY =====\n\n");
}


void jogar_partida(void) {
    char t[3][3];
    limpar_tabuleiro(t);
    total_jogadas = 0; /* zera o histórico para gravar a nova partida */

    int vez_do_humano = perguntar_quem_comeca();

    mostrar_tabuleiro(t);

    while (1) {
        if (vez_do_humano) {
            int pos = ler_jogada_humano(t);
            jogar(t, pos, HUMANO);
        } 
        else {
            int pos = escolher_jogada_computador(t);
            printf("O computador jogou na posição %d.\n", pos + 1);
            jogar(t, pos, COMPUTADOR);
        }

        mostrar_tabuleiro(t);

        /* verifica o fim do jogo */
        if (venceu(t, COMPUTADOR)) {
            printf("O computador venceu!\n");
            break;
        }
        if (venceu(t, HUMANO)) {
            printf("Você venceu!\n");
            break;
        }
        if (tabuleiro_cheio(t)) {
            printf("Empate (deu velha)!\n");
            break;
        }

        /* ninguém ganhou ainda: passa a vez */
        vez_do_humano = !vez_do_humano;
    }
}

int main(void) {
    printf("=== JOGO DA VELHA ===\n");
    printf("Você é o X e o computador é o O.\n");

    do {
        jogar_partida();

        if (perguntar_sim_nao("Quer ver o replay desta partida?")){
            mostrar_replay();
        }
    } while (perguntar_sim_nao("Jogar novamente?"));

    printf("Obrigado por jogar!\n");
    return 0;
}
