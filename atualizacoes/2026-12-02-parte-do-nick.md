# Atualizacao ParteDoNick - 02/12/2026

## Avaliacao do estado anterior

- O jogo ja tinha movimentacao, folego, cristais, armadilhas, recuperacao e um evento especial.
- A condicao de saida estava desativada: `chegouNaSaida` sempre retornava falso, impedindo a vitoria.
- A tela de fim tambem estava incompleta e nunca oferecia uma nova partida.
- O mapa de exemplo e os valores iniciais continuam definidos no codigo; o argumento de arquivo de `carregarMapa` ainda nao e usado.

## Alteracoes desta atualizacao

- A saida `S` agora e reconhecida, com verificacao de limites da posicao.
- A regra de vitoria existente foi preservada: chegar a `S` com pelo menos o minimo de cristais.
- Ao terminar, o jogo mostra o resultado e os dados da partida. `S` reinicia o mapa e os contadores; `N` encerra.
- Foram adicionados testes para saida, casa que nao e saida e posicoes fora dos limites.

## Regras atuais do mapa

- A partida comeca com 35 de folego; e preciso coletar pelo menos 3 cristais e chegar a saida.
- `C`: coleta um cristal.
- `R`: recupera 5 de folego.
- `A`: armadilha que reduz ate 3 de folego.
- `E`: evento especial que concede 1 cristal e 5 de folego.
- `S`: saida; exige o minimo de cristais indicado no painel.
- Cada movimento valido consome 1 de folego. As paredes (`#`) bloqueiam o movimento.

## Compilar e executar (Ubuntu/WSL)

No diretorio `src`, com `ncurses` instalado:

```sh
gcc -std=c11 -Wall -Wextra -o jogo main.c mapa.c jogador.c eventos.c -lncurses
./jogo
```

## Executar o teste da regra de saida

Na raiz do repositorio:

```sh
gcc -std=c11 -Wall -Wextra -Isrc -o teste_eventos tests/test_eventos.c src/eventos.c
./teste_eventos
```
