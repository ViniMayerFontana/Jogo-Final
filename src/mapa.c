#include <ncurses.h>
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

int carregarMapa(const char *nomeArquivo, Jogo *j) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if(arquivo == NULL){
        j->mensagem[0] = '\0';
        strncat(j->mensagem, "Erro ao abrir o arquivo de mapa.", sizeof(j->mensagem) - 1);
        return 0;
    }

    fgets(arquivo, sizeof(j->linhas), &j->linhas);
    fgets(arquivo, sizeof(j->colunas), &j->colunas);
    if((j->linhas < 6 || j->colunas < 8) || (j->linhas > MAX_LINHAS || j->colunas > MAX_COLUNAS)){
        printf("Erro: mapa muito pequeno. Linhas e colunas devem ser maiores ou iguais a 6 e 8, respectivamente.\n");
        fclose(arquivo);
        return 0;
    }
    fgets(arquivo, sizeof(j->energiaInicial), &j->energiaInicial);
    fgets(arquivo, sizeof(j->minimoCristais), &j->minimoCristais);
    j->energia = j->energiaInicial;

    for(int i = 0; i < j->linhas; i++){
        fgets(arquivo, sizeof(j->mapa[i]), j->mapa[i]);
        j->mapa[i][strcspn(j->mapa[i], "\r\n")] = '\0';
        if ((strlen(j->mapa[i]) != j->colunas) && (i != j->linhas - 1)) {
            printf("Erro: mapa inconsistente. Cada linha deve ter exatamente %d caracteres.\n", j->colunas);
            fclose(arquivo);
            return 0;
        }
        for (int k = 0; k < j->colunas; k++) {
            if (j->mapa[i][k] != '.' && j->mapa[i][k] != '#' && j->mapa[i][k] != 'P' && j->mapa[i][k] != 'C' && j->mapa[i][k] != 'R' && j->mapa[i][k] != 'A' && j->mapa[i][k] != 'E' && j->mapa[i][k] != 'S') {
                printf("Erro: mapa inconsistente. Caracteres invalidos encontrados.\n");
                fclose(arquivo);
                return 0;
            }
            if (j->mapa[i][k] == 'P'){
            j->linhaJ = i;
            j->colunaJ = k;
            int qtdP = 0;
            qtdP++;
            }

            if (j->mapa[i][k] == 'S'){
                int qtdS = 0;
                qtdS++;
            }
            
            if (j->mapa[i][k] == 'C'){
                int qtdC = 0;
                qtdC++;
            }

            if((qtdP == 1) && (qtdS == 1) && (qtdC >= j->minimoCristais)){
                fclose(arquivo);
                return 1;
            }
            else{
                printf("Erro: mapa inconsistente. Deve haver exatamente 1 ponto de partida (P), 1 ponto de saída (S) e pelo menos %d cristais (C).\n", j->minimoCristais);
                fclose(arquivo);
                return 0;
            }
        }
        
    }

    // const char *exemplo[8] = {
    //     "################",
    //     "#...#....C.....#",
    //     "#.#.#.##.###.#.#",
    //     "#.#R..#..A.C.#.#",
    //     "#.###.#.####.#.#",
    //     "#C..E...#..C.#S#",
    //     "#.##..#...#..C.#",
    //     "################"
    // };

    // j->linhas = 8;
    // j->colunas = 16;
    // j->energia = 35;
    // j->energiaInicial = 35;
    // j->minimoCristais = 3;
    // j->linhaJ = 1;
    // j->colunaJ = 1;

    // for (int i = 0; i < j->linhas; i++) {
    //     for (int k = 0; k < j->colunas; k++) {
    //         j->mapa[i][k] = exemplo[i][k];
    //     }
    // }

    // return 1;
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