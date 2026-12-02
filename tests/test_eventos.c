#include <assert.h>
#include "jogo.h"

int main(void) {
    Jogo jogo = {0};

    jogo.linhas = 1;
    jogo.colunas = 2;
    jogo.linhaJ = 0;
    jogo.colunaJ = 1;
    jogo.mapa[0][1] = 'S';
    assert(chegouNaSaida(&jogo));

    jogo.mapa[0][1] = '.';
    assert(!chegouNaSaida(&jogo));

    jogo.colunaJ = -1;
    assert(!chegouNaSaida(&jogo));

    jogo.colunaJ = 2;
    assert(!chegouNaSaida(&jogo));

    return 0;
}
