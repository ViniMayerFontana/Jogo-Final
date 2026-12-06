#include "jogo.h"
#include <stdio.h>
#include <string.h>
#include <ncurses.h>

void processarCasa(Jogo *j) {
    switch (j->mapa[j->linhaJ][j->colunaJ]){

        case 'C':
            j->cristais++;
            j->mapa[j->linhaJ][j->colunaJ] = '.';
            strcpy(j->mensagem, "Cristal coletado! (+1 cristal)");
        break;

        case 'R':
            j->energia += 5;
            j->mapa[j->linhaJ][j->colunaJ] = '.';
            strcpy(j->mensagem, "Recuperacao! (+5 de folego)");
        break;

        case 'A':
            if (j->energia > 2){
                j->energia -= 3;
            }
            else{
                j->energia = 0;
            }
            strcpy(j->mensagem, "Armadilha! (-3 de folego)");
            j->mapa[j->linhaJ][j->colunaJ] = '.';
        break;

        case 'E':
            j->cristais++;
            j->energia += 5;
            strcpy(j->mensagem, "Evento especial! (+1 cristal e +5 de folego)");
            j->mapa[j->linhaJ][j->colunaJ] = '.';
        break;
        
        default:
        break;
    }
}

int chegouNaSaida(Jogo *j) {
    if (j->linhaJ < 0 || j->linhaJ >= j->linhas ||
        j->colunaJ < 0 || j->colunaJ >= j->colunas) {
        return 0;
    }

    return j->mapa[j->linhaJ][j->colunaJ] == 'S';
}

int processarTurno(Jogo *j, int comando) {
    if (comando == 'q' || comando == 'Q') {
        return DESISTENCIA;
    }

    if (!movimentoValido(j, comando)) {
        strcpy(j->mensagem, "Movimento invalido!");
        return EM_ANDAMENTO;
    }

    moverJogador(&j->linhaJ, &j->colunaJ, comando);
    j->energia--;
    j->turnos++;
    processarCasa(j);

    if (chegouNaSaida(j)) {
        if (j->cristais >= j->minimoCristais) {
            return VITORIA;
        }
        snprintf(j->mensagem, TAM_MSG,
                 "Faltam %d cristal(is) para sair!",
                 j->minimoCristais - j->cristais);
    }

    if (j->energia <= 0) {
        return DERROTA;
    }

    return EM_ANDAMENTO;
}

int mostrarFimDeJogo(Jogo *jogo, int resultado) {
    int comando;

    clear();
    mvprintw(0, 0, "======================================================");

    if (resultado == VITORIA) {
        mvprintw(2, 0, "VITORIA! Saida alcancada com cristais suficientes.");
    } else if (resultado == DERROTA) {
        mvprintw(2, 0, "DERROTA! Seu folego acabou.");
    } else {
        mvprintw(2, 0, "DESISTENCIA! Partida encerrada.");
    }

    mvprintw(4, 0, "Cristais: %d de %d | Turnos: %d",
             jogo->cristais, jogo->minimoCristais, jogo->turnos);
    mvprintw(5, 0, "Folego restante: %d de %d",
             jogo->energia, jogo->energiaInicial);
    mvprintw(7, 0, "[R] Jogar novamente? [Q] Sair do jogo.");
    mvprintw(8, 0, "======================================================");
    refresh();

    do {
        comando = getch();
    } while (comando != 'r' && comando != 'R' &&
             comando != 'q' && comando != 'Q');

    return comando == 'r' || comando == 'R';
}