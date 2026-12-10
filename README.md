# Trabalho Final Algoritimos e Programação

## Integrantes:
Vinícius Mayer Fontana (00618826)
Nicolas Rafael Pierini de Lima (00619698)

## Interface escolhida:
Ncurses

## Comando de compilação 
(Deve estar dentro da pasta src):

gcc -std=c11 -Wall -Wextra -o jogo *.c -lncurses

## Regras de execução:
Para compilar e rodar o jogo, deve estar dentro da pasta src e rodar o comando (gcc -std=c11 -Wall -Wextra -o jogo *.c -lncurses) para compilar. Em seguida, rode o comando (./jogo) para rodar o executavel e jogar.

O tamanho do terminal é medido como largura × altura, e segue as seguintes regras (implementada em src/mapa.c):

Altura necessária: linhas do mapa + 7
Largura necessária: maior valor entre colunas do mapa e 54
Para mapas válidos maiores, o limite máximo é 20 linhas × 40 colunas (src/jogo.h). Nesse caso extremo, o mínimo seria 54 × 27 caracteres.

Mapa atual: 16 colunas × 8 linhas (mapa1.txt).
Dimensão mínima atual: 54 × 15 caracteres.
Configuração recomendada: 80 × 24 caracteres.

## Teclas de comando e efeitos especiais

Para movimentar o Personagem (P), pode-se utilizar WASD, as setas do teclado ou o scrol do mouse (apenas para movimentar o Personagem para cima ou para baixo).

Efeito R: +5 de Energia

Efeito A: -3 de Energia

Efeito E: +1 Cristal e +5 de Energia

## Divisão de resposnabilidades entre a dupla

Nós da dupla optamos por fazer uma divisção não muito burocrática. 

Nós optamos por criar um repositório no GitHub, onde a gente deixava a versão final na branch main e desenvolvia o código em parceria na development branch. 

A respeito da divisão das tarefas, a gente pensou que se a gente desenvolvesse o jogo determinando tarefas específicas para cada um fazer, ia dar errado, porque eventualmente um de nós iria estar ocupado e não iria conseguir fazer a sua tarefa e isso iria atrapalhar o desenvolvimento do outro, uma vez que certas tarefas requerem outras partes do código já prontas. 

Então o que a gente fez foi elaborar um passo a passo do que precisava ser feito, na ordem em que precisava ser feito, de todo o trabalho, e então, quando cada um de nós estivesse livre, a gente desenvolvia o próximo passo e dava um git push e o outro depois dava um git pull para seguir o trabalho no próximo passo. A gente depois conversava por WhatsApp ou fazia ligações para contar pro outro no que trabalhamos.Várias vezes a gente fez reuniões juntos para desenvolver o código juntos, cada um focando em alguma parte.

## Caminho de vitória:

### Usando mapa1.txt:
Passos:
4 pra baixo
6 pra direita
1 pra baixo
2 pra direita
1 pra cima
3 pra direita
1 pra baixo
2 pra direita
1 pra cima

Estatísticas:
Cristais: (4 de 3)
Folego restante: (19 de 35)
Turnos: 21

### Usando mapa2.txt
Para usar mapa 2:

Troque (#define ARQUIVO_MAPA "../mapas/mapa1.txt") por (#define ARQUIVO_MAPA "../mapas/mapa2.txt") no main.c linha 5

Passos:
4 pra baixo
9 pra direita

Estatísticas:
Cristais: (3 de 3)
Folego restante: (17 de 20)
turnos: 13

## Testes realizados

| Teste | Como testei | Resultado obtido |

| Movimento bloqueado | tentei andar contra '#' | jogadores não move, não gasta fôlego nem turno |

| Coleta de cristal | pisou em 'C' | contador subiu e a casa virou '.' |

| Evento R / A / E | pisou e depois voltou | efeito único; casas viraram '.' |

| Saída sem cristais | entrou em 'S' com 2/3 | avisa quantos faltam e a partida continua |

| Vitória | rota do mapa2 | venceu em 13 movimentos com 4 de fôlego restante |

| Derrota | deixou o fôlego zerar fora do 'S' | tela de derrota |

| Desistência / Reinício | 'Q' e 'R' | telas corretas; reinício zera tudo |

| Mapa inválido (sem 'S', 2 'P', 'X', linha curta) | suite tests/test_eventos.c | os 4 rejeitados com mensagens específicas |

| Arquivo ausente | renomeou mapas/mapa1.txt | mensagem clara, encerra sem travar |

| Tela pequena | terminal menor que o mapa | mensagem com tamanho necessário |