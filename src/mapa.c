#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "jogo.h"

/* Funcoes auxiliares internas (static) adaptadas do seu hudInfos.c */
static void desenharLinhaChars(int n, char c) {
    for (int i = 0; i < n; i++) {
        addch(c);
    }
}

static void desenharBarraFolego(int atual, int maxima) {
    int larguraBarra = 20; /* tamanho fixo da barra para caber bem no terminal 80x24 */
    int cheios = 0;

    if (maxima > 0) {
        cheios = (atual * larguraBarra) / maxima;
    }
    if (cheios > larguraBarra) {
        cheios = larguraBarra; /* trava no maximo se pegar bonus em R */
    }
    if (cheios < 0) {
        cheios = 0;
    }

    addch('[');
    desenharLinhaChars(cheios, '#');
    desenharLinhaChars(larguraBarra - cheios, '.');
    addch(']');
}

static void desenharPainel(Jogo *j, int linhaInicio) {
    int cristaisFaltantes = j->minimoCristais - j->cristais;

    mvprintw(linhaInicio,     0, "====================================================");
    mvprintw(linhaInicio + 1, 0, " Folego  : ");
    desenharBarraFolego(j->energia, j->energiaInicial);
    printw(" %d / %d", j->energia, j->energiaInicial);

    if (cristaisFaltantes > 0) {
        mvprintw(linhaInicio + 2, 0, " Cristais: %d de %d (faltam %d)",
                 j->cristais, j->minimoCristais, cristaisFaltantes);
    } else {
        mvprintw(linhaInicio + 2, 0, " Cristais: %d de %d (saida liberada!)",
                 j->cristais, j->minimoCristais);
    }

    mvprintw(linhaInicio + 3, 0, " Turnos  : %d  |  [Setas/WASD] Mover  [Q] Desistir", j->turnos);
    mvprintw(linhaInicio + 4, 0, "====================================================");
    mvprintw(linhaInicio + 5, 0, " Status  : %s", j->mensagem);
}

int telaCabe(Jogo *j) {
    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);
    /* Precisa da altura do mapa + 7 linhas do painel e largura minima de 54 colunas */
    int larguraNecessaria = (j->colunas > 54) ? j->colunas : 54;
    return (maxY >= j->linhas + 7 && maxX >= larguraNecessaria);
}

void desenharJogo(Jogo *j) {
    clear();

    /* Desenha a matriz do mapa caractere a caractere */
    for (int i = 0; i < j->linhas; i++) {
        for (int k = 0; k < j->colunas; k++) {
            if (i == j->linhaJ && k == j->colunaJ) {
                mvaddch(i, k, '@');
            } else {
                mvaddch(i, k, j->mapa[i][k]);
            }
        }
    }

    /* Desenha o seu painel estilizado logo abaixo do mapa */
    desenharPainel(j, j->linhas + 1);

    refresh();
}

static int lerInteiro(FILE *arquivo, int *valor) {
    char token[64];
    char *fim;
    long numero;

    if (fscanf(arquivo, "%63s", token) != 1) {
        return 0;
    }

    errno = 0;
    numero = strtol(token, &fim, 10);
    if (fim == token || *fim != '\0' || errno == ERANGE ||
        numero < INT_MIN || numero > INT_MAX) {
        return 0;
    }

    *valor = (int)numero;
    return 1;
}

static int falhaAoCarregar(FILE *arquivo, Jogo *j, const char *mensagem) {
    if (arquivo != NULL) {
        fclose(arquivo);
    }
    if (j != NULL) {
        snprintf(j->mensagem, TAM_MSG, "%s", mensagem);
    }
    return 0;
}

int carregarMapa(const char *nomeArquivo, Jogo *j) {
    FILE *arquivo;
    Jogo mapa = {0};
    char linha[MAX_COLUNAS + 3];
    int qtdP = 0, qtdS = 0, qtdC = 0;

    if (j == NULL) {
        return 0;
    }
    if (nomeArquivo == NULL) {
        return falhaAoCarregar(NULL, j, "Nome do arquivo de mapa invalido.");
    }

    arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        return falhaAoCarregar(NULL, j, "Nao foi possivel abrir o arquivo de mapa.");
    }

    if (!lerInteiro(arquivo, &mapa.linhas) ||
        !lerInteiro(arquivo, &mapa.colunas) ||
        !lerInteiro(arquivo, &mapa.energiaInicial) ||
        !lerInteiro(arquivo, &mapa.minimoCristais)) {
        return falhaAoCarregar(arquivo, j, "Cabecalho do mapa invalido.");
    }

    if (mapa.linhas < 6 || mapa.linhas > MAX_LINHAS ||
        mapa.colunas < 8 || mapa.colunas > MAX_COLUNAS) {
        return falhaAoCarregar(arquivo, j, "Dimensoes do mapa fora dos limites.");
    }
    if (mapa.energiaInicial <= 0 || mapa.minimoCristais < 0) {
        return falhaAoCarregar(arquivo, j, "Energia ou minimo de cristais invalido.");
    }

    mapa.energia = mapa.energiaInicial;
    int caractere;
    do {
        caractere = fgetc(arquivo);
    } while (caractere != EOF && isspace((unsigned char)caractere));
    if (caractere == EOF || ungetc(caractere, arquivo) == EOF) {
        return falhaAoCarregar(arquivo, j, "O arquivo nao contem o grid do mapa.");
    }

    for (int i = 0; i < mapa.linhas; i++) {
        size_t tamanho;

        if (fgets(linha, sizeof(linha), arquivo) == NULL) {
            return falhaAoCarregar(arquivo, j, "O mapa tem menos linhas que o informado.");
        }

        linha[strcspn(linha, "\r\n")] = '\0';
        tamanho = strlen(linha);
        if (tamanho != (size_t)mapa.colunas) {
            return falhaAoCarregar(arquivo, j, "Linha do mapa com largura incorreta.");
        }

        for (int k = 0; k < mapa.colunas; k++) {
            char casa = linha[k];

            if (strchr(".#PCRAES", casa) == NULL) {
                return falhaAoCarregar(arquivo, j, "O mapa contem um caractere invalido.");
            }

            mapa.mapa[i][k] = casa;
            if (casa == 'P') {
                qtdP++;
                mapa.linhaJ = i;
                mapa.colunaJ = k;
                mapa.mapa[i][k] = '.';
            } else if (casa == 'S') {
                qtdS++;
            } else if (casa == 'C') {
                qtdC++;
            }
        }
    }

    for (int caractere = fgetc(arquivo);
         caractere != EOF;
         caractere = fgetc(arquivo)) {
        if (!isspace((unsigned char)caractere)) {
            return falhaAoCarregar(arquivo, j, "O arquivo contem linhas extras apos o mapa.");
        }
    }
    if (ferror(arquivo)) {
        return falhaAoCarregar(arquivo, j, "Erro ao ler o arquivo de mapa.");
    }
    if (qtdP != 1 || qtdS != 1 || qtdC < mapa.minimoCristais) {
        return falhaAoCarregar(arquivo, j,
                               "O mapa precisa de um P, um S e cristais suficientes.");
    }
    if (fclose(arquivo) != 0) {
        snprintf(j->mensagem, TAM_MSG, "%s", "Erro ao fechar o arquivo de mapa.");
        return 0;
    }

    mapa.mensagem[0] = '\0';
    *j = mapa;
    return 1;
}

int movimentoValido(Jogo *j, int comando) {
    int proxL = j->linhaJ;
    int proxC = j->colunaJ;

    if (comando == KEY_UP || comando == 'w' || comando == 'W') {
        proxL--;
    } else if (comando == KEY_DOWN || comando == 's' || comando == 'S') {
        proxL++;
    } else if (comando == KEY_LEFT || comando == 'a' || comando == 'A') {
        proxC--;
    } else if (comando == KEY_RIGHT || comando == 'd' || comando == 'D') {
        proxC++;
    } else {
        return 0;
    }

    if (proxL < 0 || proxL >= j->linhas || proxC < 0 || proxC >= j->colunas) {
        return 0;
    }
    if (j->mapa[proxL][proxC] == '#') {
        return 0;
    }

    return 1;
}