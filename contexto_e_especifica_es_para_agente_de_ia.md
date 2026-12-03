# Contexto do Projeto: Expedição na Ilha dos Algoritmos (INF01202)

Este documento fornece o contexto técnico, as regras do enunciado e o estado atual do repositório para orientar assistentes de IA durante o desenvolvimento.

---

## 1. Visão Geral e Fluxo de Trabalho (Git)
- **Disciplina:** INF01202 — Algoritmos e Programação (UFRGS).
- **Objetivo:** Jogo de exploração por turnos em C utilizando a biblioteca **`ncurses`** (interface textual no terminal).
- **Fluxo Git:**
  - Todo desenvolvimento ocorre exclusivamente na branch **`development`**.
  - Apenas versões testadas e compilando sem erros ou warnings são mescladas (*merge*) na branch **`main`**.
- **Ambiente de Compilação:** Linux / WSL (Ubuntu) com GCC.
  - **Comando obrigatório de compilação:**
    ```bash
    gcc -std=c11 -Wall -Wextra -o jogo src/*.c -lncurses
    ```
  - **Regra crítica (R12):** O código deve compilar com **zero erros e zero warnings** sob `-std=c11 -Wall -Wextra`.

---

## 2. Arquitetura Modular e Contratos (`src/jogo.h`)
O projeto é dividido em 4 módulos `.c` e 1 cabeçalho `.h` com *include guard* (`#ifndef JOGO_H`). **Não altere as assinaturas de funções nem os nomes dos campos da `struct Jogo` sem atualizar todos os módulos.**

### Estrutura de Dados Principal
```c
#define MAX_LINHAS 20
#define MAX_COLUNAS 40
#define TAM_MSG 80

#define EM_ANDAMENTO 0
#define VITORIA 1
#define DERROTA 2
#define DESISTENCIA 3

typedef struct {
    char mapa[MAX_LINHAS][MAX_COLUNAS];
    int linhas, colunas;
    int linhaJ, colunaJ;
    int energia;          /* Fôlego atual */
    int energiaInicial;   /* Fôlego inicial lido do arquivo (usado na barra visual) */
    int minimoCristais;
    int cristais, turnos;
    char mensagem[TAM_MSG];
} Jogo;
```

### Divisão de Responsabilidades por Arquivo
1. **`src/main.c`:** Inicialização do `ncurses` (`initscr`, `cbreak`, `noecho`, `keypad`, `curs_set(0)`), laço externo de repetição de partida (`do ... while (jogarDeNovo)`), laço interno de turnos, verificação de desistência (`Q`/`q`), ordem oficial de eventos do turno e encerramento (`endwin()`).
2. **`src/mapa.c`:**
   - `int carregarMapa(const char *nomeArquivo, Jogo *j);` — Leitura e validação rigorosa do arquivo texto de mapa.
   - `int telaCabe(Jogo *j);` — Verifica se `LINES` e `COLS` do terminal comportam o mapa + painel (7 linhas extras, mínimo 54 colunas).
   - `void desenharJogo(Jogo *j);` — Renderiza a matriz caractere a caractere, desenha `@` na posição `(linhaJ, colunaJ)` sem alterar a matriz e exibe o painel inferior (com o rótulo obrigatório **`Folego`**).
   - `int movimentoValido(Jogo *j, int comando);` — Valida teclas (Setas ou `WASD` maiúsculo/minúsculo), limites da matriz e colisão com `#`.
3. **`src/jogador.c`:**
   - `void moverJogador(int *linha, int *coluna, int comando);` — Atualiza `*linha` e `*coluna` por ponteiro após validação.
4. **`src/eventos.c`:**
   - `void processarCasa(Jogo *j);` — Aplica efeitos de cristais e eventos na posição atual e limpa a casa para `'.'`.
   - `int chegouNaSaida(Jogo *j);` — Retorna `1` se `j->mapa[j->linhaJ][j->colunaJ] == 'S'`, senão `0`.
   - `int mostrarFimDeJogo(Jogo *j, int resultado);` — Tela dedicada de fim de partida (Vitória, Derrota ou Desistência) aguardando exclusivamente `[R]` (retorna `1`) ou `[Q]` (retorna `0`).

---

## 3. Regras de Negócio e Restrições Críticas
- **Nunca usar `printf` ou `scanf` enquanto o `ncurses` estiver ativo** (use apenas `printw`, `mvprintw`, `addch`, `mvaddch`, `getch`). Exceção: mensagens de erro fatais no `main.c` imediatamente após chamar `endwin()`.
- **Rótulo obrigatório:** A energia deve ser exibida na tela com a palavra **`Folego`**.
- **Ordem exata de execução após movimento válido:**
  1. Deslocar jogador (`moverJogador`), decrementar `energia` em 1, incrementar `turnos` em 1.
  2. Aplicar efeito da casa (`processarCasa`).
  3. Verificar saída (`chegouNaSaida`): se `cristais >= minimoCristais`, resultado = `VITORIA` (vence mesmo se `energia` chegou a `0` neste passo); senão, atualiza `mensagem` e continua.
  4. Verificar derrota: se `resultado == EM_ANDAMENTO && energia <= 0`, resultado = `DERROTA`.
- **Símbolos do Mapa e Efeitos Definidos pela Dupla:**
  - `P`: Posição inicial do jogador (ao carregar o arquivo, salva-se `(linhaJ, colunaJ)` e substitui-se `P` por `.` na matriz).
  - `.`: Caminho livre.
  - `#`: Obstáculo intransponível.
  - `C`: Cristal (`+1` cristal, casa vira `.`).
  - `R`: Recuperação (`+5` de fôlego, casa vira `.`).
  - `A`: Armadilha (`-3` de fôlego, travando em `0` se ficar negativo; casa vira `.`).
  - `E`: Evento especial da dupla (`+1` cristal e `+5` de fôlego, casa vira `.`).
  - `S`: Saída.

---

## 4. Requisitos Obrigatórios de Leitura e Validação de Mapa (`carregarMapa`)
O arquivo de mapa tem o formato:
- Linha 1: `<linhas> <colunas>`
- Linha 2: `<energiaInicial> <minimoCristais>`
- Linhas seguintes: grade de caracteres.

A função `carregarMapa` deve retornar `0` e preencher `j->mensagem` com motivo claro se ocorrer qualquer erro:
1. Falha ao abrir arquivo (`fopen == NULL`).
2. Dimensões fora do intervalo permitido: mínimo `6x8` (Requisito R1) e máximo `MAX_LINHAS x MAX_COLUNAS` (`20x40`).
3. Energia inicial `<= 0` ou mínimo de cristais `< 0`.
4. Quantidade de linhas do mapa diferente do informado na Linha 1, ou linha com comprimento diferente de `colunas` (lembrar de remover `\r` e `\n` com `strcspn(linha, "\r\n")`).
5. Presença de qualquer caractere fora do conjunto `{'.', '#', 'P', 'C', 'R', 'A', 'E', 'S'}`.
6. Quantidade de `'P'` diferente de `1` ou quantidade de `'S'` diferente de `1`.
7. Total de `'C'` no mapa menor que `minimoCristais`.
8. Sempre fechar o arquivo com `fclose` antes de retornar.

---

## 5. Estado Atual do Repositório (`development`)
- **Concluído:**
  - Estrutura de diretórios e compilação no WSL com `ncurses`.
  - `src/jogo.h` definido.
  - `src/main.c` implementado com o laço principal completo.
  - `src/jogador.c` implementado (`moverJogador`).
  - `src/mapa.c` com `telaCabe`, `desenharJogo` (incluindo barra visual de fôlego) e `movimentoValido` implementados. `carregarMapa` ainda usa matriz *hardcoded* temporária.
- **Pendente:**
  1. Finalizar `src/eventos.c` (`processarCasa`, `chegouNaSaida` e `mostrarFimDeJogo`).
  2. Substituir `carregarMapa` temporário em `src/mapa.c` pela leitura e validação real de arquivo texto.
  3. Criar diretório `mapas/` na raiz com `mapa1.txt` (exemplo) e `mapa2.txt` (mapa autoral da dupla, respeitando mínimos: 6x8, 6 `#`, 3 `C`, 3 eventos com ao menos 1 `R` e 1 `A`).
  4. Limpar pastas de rascunho (`arquivos soltos/`, binário `jogo` solto) antes do empacotamento final.
  5. Documentação final (`README.md`, `relatorio.pdf`, `apresentacao.pdf` e relatório individual).

---

## 6. Diretrizes de Postura para a IA
- Auxilie de forma incremental, respeitando a divisão modular existente.
- Explique o porquê de ponteiros, structs e funções de biblioteca C (didática para estudantes de 1º semestre).
- Evite reescrever arquivos inteiros sem necessidade; foque na função específica que a dupla está desenvolvendo no momento.