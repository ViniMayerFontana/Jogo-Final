#include <assert.h>
#include <string.h>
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

    assert(carregarMapa("mapas/mapa1.txt", &jogo));
    assert(jogo.linhas == 8);
    assert(jogo.colunas == 16);
    assert(jogo.energia == 35);
    assert(jogo.minimoCristais == 3);
    assert(jogo.linhaJ == 1);
    assert(jogo.colunaJ == 1);

    assert(!carregarMapa("tests/fixtures/mapa_caractere_invalido.txt", &jogo));
    assert(strstr(jogo.mensagem, "caractere invalido") != NULL);

    return 0;
}
