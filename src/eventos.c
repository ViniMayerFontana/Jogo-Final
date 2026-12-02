#include "jogo.h"
#include <string.h>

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
