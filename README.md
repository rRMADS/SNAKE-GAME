# Snake Game - Projeto Academico de Estrutura de Dados

Jogo da cobrinha desenvolvido em **linguagem C** como projeto academico da disciplina de **Estrutura de Dados**. O projeto aplica conceitos fundamentais da disciplina em um contexto pratico e interativo, rodando diretamente no terminal do Windows.

---

## Objetivo do Projeto

Demonstrar na pratica o uso de estruturas de dados e logica de programacao por meio do desenvolvimento de um jogo classico, abordando:

- **Arrays** para representacao do corpo da cobra
- **Manipulacao de arquivos** para persistencia de dados (recorde)
- **Lacos de repeticao e condicionais** para controle do fluxo do jogo
- **Funcoes modulares** para organizacao e reutilizacao do codigo

---

## Como o Jogo Funciona

### Tela Inicial
O jogador informa seu nome e escolhe o nivel de dificuldade:

| Nivel   | Velocidade Inicial |
|---------|--------------------|
| Facil   | 150ms por frame    |
| Medio   | 110ms por frame    |
| Dificil | 75ms por frame     |

### Regras
- A cobra se movimenta pelo campo 30x30
- Ao comer uma fruta, a cobra cresce 1 segmento e ganha 10 pontos
- A velocidade aumenta levemente a cada fruta comida
- O jogo termina ao colidir com as **paredes** ou com o **proprio corpo**
- O maior score e salvo automaticamente em arquivo

### Controles

| Tecla     | Acao             |
|-----------|------------------|
| W / Seta Cima    | Mover para cima    |
| S / Seta Baixo   | Mover para baixo   |
| A / Seta Esquerda| Mover para esquerda|
| D / Seta Direita | Mover para direita |
| P         | Pausar/Continuar |
| X         | Sair do jogo     |

---

## Estrutura do Codigo

O codigo esta organizado em funcoes, cada uma com uma responsabilidade especifica:

| Funcao              | Responsabilidade                                                                 |
|---------------------|----------------------------------------------------------------------------------|
| `cor()`             | Altera a cor do texto no console                                                 |
| `xy()`              | Posiciona o cursor em uma coordenada (x, y) na tela                              |
| `salvarRecorde()`   | Grava o recorde atual em arquivo                                                 |
| `carregarRecorde()` | Le o recorde salvo do arquivo                                                    |
| `gerarFruta()`      | Gera a fruta em posicao aleatoria, sem sobrepor a cobra                          |
| `iniciar()`         | Reseta todas as variaveis para uma nova partida                                  |
| `desenhar()`        | Percorre o campo 30x30 e desenha cada celula (parede, cobra, fruta ou vazio)     |
| `entrada()`         | Captura o input do teclado sem bloquear o jogo                                   |
| `logica()`          | Movimenta a cobra, verifica colisoes e trata o consumo de frutas                 |
| `telaInicio()`      | Exibe a tela inicial e solicita o nome do jogador                                |
| `telaDificuldade()` | Exibe o menu de selecao de dificuldade                                           |
| `telaGameOver()`    | Exibe as estatisticas da partida e opcoes de reiniciar ou sair                   |
| `main()`            | Funcao principal que organiza o fluxo geral do programa                          |

---

## Conceitos de Estrutura de Dados Aplicados

### Arrays (Vetores)
O corpo da cobra e armazenado em dois arrays paralelos (`caudaX[]` e `caudaY[]`), onde cada indice representa um segmento do corpo. A cada frame, os valores sao deslocados sequencialmente para simular o movimento — cada segmento assume a posicao do anterior.

### Manipulacao de Arquivos
O sistema de recorde utiliza leitura e escrita em arquivo (`fopen`, `fprintf`, `fscanf`), demonstrando persistencia de dados entre execucoes do programa.

### Game Loop
O programa utiliza um laco principal que executa tres etapas a cada ciclo:
1. **Desenhar** — renderiza o estado atual do jogo na tela
2. **Entrada** — captura o input do jogador
3. **Logica** — atualiza posicoes, verifica colisoes e trata eventos

Esse padrao e a base de qualquer sistema interativo em tempo real.

### Busca Linear
A verificacao de colisao com o corpo da cobra e a validacao da posicao da fruta utilizam busca linear nos arrays, percorrendo os elementos ate encontrar uma correspondencia.

---

## Como Compilar e Executar

### Pre-requisitos
- Sistema operacional **Windows**
- Compilador C compativel (GCC/MinGW)

### Compilacao
```bash
gcc snake.c -o snake.exe
```

### Execucao
```bash
./snake.exe
```

---

## Tecnologias Utilizadas

- **Linguagem C**
- **API do Windows** (`windows.h`) — cores, posicionamento de cursor e controle do console
- **conio.h** — captura de teclas em tempo real sem bloqueio

---

## Autor

Desenvolvido como projeto academico da disciplina de **Estrutura de Dados**.
