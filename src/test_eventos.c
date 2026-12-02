#include <stdio.h>
#include "jogo.h"
#include "eventos.c"

static int testarSaida(const char *descricao, Jogo *jogo, int esperado) {
    int resultado = chegouNaSaida(jogo);
    int passou = resultado == esperado;

    printf("%s (linha=%d, coluna=%d): %s - %s\n",
           descricao, jogo->linhaJ, jogo->colunaJ,
           resultado ? "VERDADEIRO" : "FALSO",
           passou ? "PASSOU" : "FALHOU");

    return passou;
}

int main(void) {
    Jogo jogo = {0};
    int testesFalhos = 0;

    jogo.linhas = 2;
    jogo.colunas = 3;
    jogo.mapa[1][2] = 'S';

    jogo.linhaJ = 1;
    jogo.colunaJ = 2;
    testesFalhos += !testarSaida("Jogador na saida", &jogo, 1);

    jogo.linhaJ = 0;
    jogo.colunaJ = 0;
    testesFalhos += !testarSaida("Jogador em casa comum", &jogo, 0);

    jogo.linhaJ = -1;
    jogo.colunaJ = 0;
    testesFalhos += !testarSaida("Linha antes do mapa", &jogo, 0);

    jogo.linhaJ = jogo.linhas;
    jogo.colunaJ = 0;
    testesFalhos += !testarSaida("Linha depois do mapa", &jogo, 0);

    jogo.linhaJ = 0;
    jogo.colunaJ = -1;
    testesFalhos += !testarSaida("Coluna antes do mapa", &jogo, 0);

    jogo.colunaJ = jogo.colunas;
    testesFalhos += !testarSaida("Coluna depois do mapa", &jogo, 0);

    printf("\nResultado final: %s (%d teste(s) falharam)\n",
           testesFalhos == 0 ? "TODOS PASSARAM" : "HA FALHAS",
           testesFalhos);

    return testesFalhos == 0 ? 0 : 1;
}
