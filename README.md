# Jogo da Velha em C — TP03

Trabalho Prático 03

**Grupo 4** — desafio extra: replay da última partida.

## Integrantes

- Carlos Eduardo
- Davi Rocha
- Dimitri Spinassé
- Gabriel Melo

## Como compilar e executar

Precisa do compilador `gcc`.

```bash
gcc -Wall -o jogo_da_velha jogo_da_velha.c
./jogo_da_velha
```

No Windows (MinGW), o executável será `jogo_da_velha.exe`.

## Como jogar

1. O programa pergunta quem começa: você ou o computador.
2. Você é o **X** e o computador é o **O**.
3. As casas vazias mostram o número da posição (1 a 9). Para jogar, digite o número da casa:

```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

4. Se você digitar algo inválido (letra, número fora de 1–9 ou casa ocupada), o programa avisa e pede de novo.
5. No fim, o jogo anuncia se o computador venceu ou se deu empate.
6. Depois da partida, você pode **ver o replay** e escolher se quer jogar de novo.

## Estratégia do computador

O computador usa o algoritmo **minimax**. A ideia é simples:

- Em cada jogada, ele testa todas as casas livres.
- Para cada uma, imagina como o jogo continuaria até o fim, supondo que o adversário também jogue o melhor possível.
- Dá uma nota para cada final: vitória do computador (nota alta), empate (zero) ou vitória do humano (nota baixa).
- Escolhe a casa com a melhor nota.

Como ele analisa **todas** as possibilidades, nunca perde: o resultado é sempre vitória do computador ou empate. Também preferimos vitórias mais rápidas (a nota diminui conforme o jogo demora), então ele não enrola quando já pode ganhar.

Testamos com um programa auxiliar que joga todas as partidas possíveis do humano (começando ele ou o computador): em nenhuma o humano venceu.

## Desafio do Grupo 4 — Replay

Durante a partida, cada jogada (posição e quem jogou) é guardada em dois vetores: `historico_pos` e `historico_jogador`. Quando a partida termina, o programa pergunta se você quer ver o replay. Se sim, ele refaz o jogo do zero num tabuleiro vazio, mostrando o tabuleiro depois de cada jogada. O histórico é zerado quando começa uma nova partida, então o replay sempre mostra a **última** partida.

## Organização do código

| Função | O que faz |
|---|---|
| `limpar_tabuleiro` | esvazia o tabuleiro |
| `mostrar_tabuleiro` | desenha o tabuleiro na tela |
| `jogar` | coloca a jogada e grava no histórico |
| `casa_livre` | verifica se uma casa está vazia |
| `venceu` | verifica linhas, colunas e diagonais |
| `tabuleiro_cheio` | detecta empate |
| `minimax` | calcula a nota de uma situação do jogo |
| `escolher_jogada_computador` | escolhe a melhor casa para o computador |
| `ler_jogada_humano` | lê e valida a jogada do jogador |
| `perguntar_quem_comeca` | escolha de quem inicia |
| `mostrar_replay` | mostra a última partida passo a passo |
| `jogar_partida` | controla uma partida do começo ao fim |
