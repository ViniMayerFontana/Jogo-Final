#include <assert.h>
#include <string.h>
#include "jogo.h"

#define MAX_CRISTAIS_TESTE 8

typedef struct {
    int linha;
    int coluna;
    int cristais;
    int distancia;
} EstadoBusca;

static int menorCaminhoVitoria(const Jogo *jogo) {
    static EstadoBusca fila[MAX_LINHAS * MAX_COLUNAS *
                            (1 << MAX_CRISTAIS_TESTE)];
    static unsigned char visitados[MAX_LINHAS][MAX_COLUNAS]
                                  [1 << MAX_CRISTAIS_TESTE];
    int indiceCristal[MAX_LINHAS][MAX_COLUNAS];
    int totalCristais = 0;
    int inicio = 0;
    int fim = 0;
    const int deltaLinha[] = {-1, 1, 0, 0};
    const int deltaColuna[] = {0, 0, -1, 1};

    memset(visitados, 0, sizeof(visitados));
    for (int i = 0; i < MAX_LINHAS; i++) {
        for (int k = 0; k < MAX_COLUNAS; k++) {
            indiceCristal[i][k] = -1;
            if (i < jogo->linhas && k < jogo->colunas &&
                jogo->mapa[i][k] == 'C') {
                assert(totalCristais < MAX_CRISTAIS_TESTE);
                indiceCristal[i][k] = totalCristais++;
            }
        }
    }

    fila[fim++] = (EstadoBusca){
        jogo->linhaJ, jogo->colunaJ, 0, 0
    };
    visitados[jogo->linhaJ][jogo->colunaJ][0] = 1;

    while (inicio < fim) {
        EstadoBusca atual = fila[inicio++];
        int cristaisColetados = 0;

        for (int bits = atual.cristais; bits != 0; bits >>= 1) {
            cristaisColetados += bits & 1;
        }
        if (jogo->mapa[atual.linha][atual.coluna] == 'S' &&
            cristaisColetados >= jogo->minimoCristais) {
            return atual.distancia;
        }

        for (int direcao = 0; direcao < 4; direcao++) {
            int linha = atual.linha + deltaLinha[direcao];
            int coluna = atual.coluna + deltaColuna[direcao];
            int cristais = atual.cristais;
            int bitCristal;

            if (linha < 0 || linha >= jogo->linhas ||
                coluna < 0 || coluna >= jogo->colunas ||
                jogo->mapa[linha][coluna] == '#') {
                continue;
            }
            bitCristal = indiceCristal[linha][coluna];
            if (bitCristal >= 0) {
                cristais |= 1 << bitCristal;
            }
            if (!visitados[linha][coluna][cristais]) {
                visitados[linha][coluna][cristais] = 1;
                fila[fim++] = (EstadoBusca){
                    linha, coluna, cristais, atual.distancia + 1
                };
            }
        }
    }

    return -1;
}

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

    assert(carregarMapa("mapas/mapa2.txt", &jogo));
    assert(jogo.linhas == 8);
    assert(jogo.colunas == 12);
    assert(jogo.energiaInicial == 20);
    assert(jogo.minimoCristais == 3);

    int cristais = 0, obstaculos = 0, eventos = 0;
    for (int i = 0; i < jogo.linhas; i++) {
        for (int k = 0; k < jogo.colunas; k++) {
            char casa = jogo.mapa[i][k];
            cristais += casa == 'C';
            obstaculos += casa == '#';
            eventos += casa == 'R' || casa == 'A' || casa == 'E';
        }
    }
    assert(cristais == 5);
    assert(obstaculos >= 6);
    assert(eventos >= 3);
    assert(jogo.minimoCristais * 100 >= cristais * 50);
    assert(jogo.minimoCristais * 100 <= cristais * 70);
    int caminhoMinimo = menorCaminhoVitoria(&jogo);
    assert(caminhoMinimo == 13);
    assert(jogo.energiaInicial * 10 >= caminhoMinimo * 14);
    assert(jogo.energiaInicial * 10 <= caminhoMinimo * 16);

    const int rotaMapa2[] = {
        's', 's', 'd', 'd', 'd', 'd', 'd', 'd', 'd', 'd', 'd', 's', 's'
    };
    int resultado = EM_ANDAMENTO;
    for (size_t i = 0; i < sizeof(rotaMapa2) / sizeof(rotaMapa2[0]); i++) {
        jogo.mensagem[0] = '\0';
        resultado = processarTurno(&jogo, rotaMapa2[i]);
    }
    assert(resultado == VITORIA);
    assert(jogo.cristais == 3 && jogo.turnos == 13 && jogo.energia == 4);

    Jogo movimento = {0};
    movimento.linhas = 3;
    movimento.colunas = 3;
    movimento.linhaJ = 1;
    movimento.colunaJ = 1;
    movimento.energia = 10;
    movimento.turnos = 4;
    movimento.mapa[0][1] = '#';
    assert(processarTurno(&movimento, 'w') == EM_ANDAMENTO);
    assert(movimento.energia == 10 && movimento.turnos == 4);
    assert(movimento.linhaJ == 1 && movimento.colunaJ == 1);
    assert(strcmp(movimento.mensagem, "Movimento invalido!") == 0);
    assert(processarTurno(&movimento, 'd') == EM_ANDAMENTO);
    assert(movimento.energia == 9 && movimento.turnos == 5);
    assert(movimento.colunaJ == 2);

    Jogo partida = {0};
    partida.linhas = 3;
    partida.colunas = 3;
    partida.linhaJ = 1;
    partida.colunaJ = 1;
    partida.energia = 5;
    partida.minimoCristais = 1;
    partida.mapa[1][2] = 'S';
    assert(processarTurno(&partida, 'd') == EM_ANDAMENTO);
    assert(partida.energia == 4 && partida.turnos == 1);
    assert(strstr(partida.mensagem, "Faltam 1 cristal") != NULL);

    partida = (Jogo){0};
    partida.linhas = 3;
    partida.colunas = 3;
    partida.linhaJ = 1;
    partida.colunaJ = 1;
    partida.energia = 1;
    partida.minimoCristais = 1;
    partida.cristais = 1;
    partida.mapa[1][2] = 'S';
    assert(processarTurno(&partida, 'd') == VITORIA);
    assert(partida.energia == 0);

    partida = (Jogo){0};
    partida.linhas = 3;
    partida.colunas = 3;
    partida.linhaJ = 1;
    partida.colunaJ = 1;
    partida.energia = 1;
    partida.minimoCristais = 1;
    partida.mapa[1][2] = 'S';
    assert(processarTurno(&partida, 'd') == DERROTA);
    assert(partida.energia == 0 && partida.cristais == 0);

    partida = (Jogo){0};
    partida.linhas = 3;
    partida.colunas = 3;
    partida.linhaJ = 1;
    partida.colunaJ = 1;
    partida.energia = 1;
    assert(processarTurno(&partida, 's') == DERROTA);
    assert(partida.energia == 0 && partida.turnos == 1);

    partida = (Jogo){0};
    partida.energia = 5;
    assert(processarTurno(&partida, 'Q') == DESISTENCIA);
    assert(partida.energia == 5 && partida.turnos == 0);

    jogo = (Jogo){0};
    jogo.mapa[0][0] = 'C';
    processarCasa(&jogo);
    assert(jogo.cristais == 1 && jogo.mapa[0][0] == '.');
    processarCasa(&jogo);
    assert(jogo.cristais == 1);

    jogo.mapa[0][0] = 'R';
    jogo.energia = 10;
    processarCasa(&jogo);
    assert(jogo.energia == 15 && jogo.mapa[0][0] == '.');
    processarCasa(&jogo);
    assert(jogo.energia == 15);

    jogo.mapa[0][0] = 'A';
    jogo.energia = 2;
    processarCasa(&jogo);
    assert(jogo.energia == 0 && jogo.mapa[0][0] == '.');
    processarCasa(&jogo);
    assert(jogo.energia == 0);

    jogo.mapa[0][0] = 'E';
    jogo.energia = 10;
    processarCasa(&jogo);
    assert(jogo.energia == 15 && jogo.cristais == 2);
    assert(jogo.mapa[0][0] == '.');
    processarCasa(&jogo);
    assert(jogo.energia == 15 && jogo.cristais == 2);

    assert(!carregarMapa("tests/fixtures/mapa_caractere_invalido.txt", &jogo));
    assert(strstr(jogo.mensagem, "caractere invalido") != NULL);
    assert(!carregarMapa("tests/fixtures/mapa_sem_saida.txt", &jogo));
    assert(strstr(jogo.mensagem, "P, um S") != NULL);
    assert(!carregarMapa("tests/fixtures/mapa_dois_jogadores.txt", &jogo));
    assert(strstr(jogo.mensagem, "P, um S") != NULL);
    assert(!carregarMapa("tests/fixtures/mapa_linha_curta.txt", &jogo));
    assert(strstr(jogo.mensagem, "largura incorreta") != NULL);

    return 0;
}
