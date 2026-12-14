# 🛒 EP 11 -- Caixas do Supermercado

Implementação de um sistema de gerenciamento de filas de supermercado
utilizando **filas encadeadas (TAD Queue)**, desenvolvida como atividade
prática da disciplina de Estrutura de Dados do curso de Bacharelado em
Sistemas de Informação (BSI) do IFES.

O exercício simula o funcionamento de três caixas de supermercado, cada
um com sua própria fila de clientes. O sistema processa eventos de
chegada, atendimento e fechamento de caixas, buscando manter as filas
equilibradas.

## 🎯 Objetivos

-   Implementar um Tipo Abstrato de Dado (TAD) de fila encadeada;
-   Compreender o funcionamento da estrutura FIFO (*First In, First
    Out*);
-   Trabalhar com alocação dinâmica de memória e manipulação de
    ponteiros;
-   Implementar operações eficientes de inserção e remoção;
-   Gerenciar múltiplas filas simultaneamente;
-   Praticar a leitura de arquivos e o processamento de eventos;
-   Validar entradas e índices utilizados no gerenciamento dos caixas;
-   Garantir a liberação correta da memória alocada.

## ⚙️ Funcionamento

O supermercado possui três caixas, identificados pelos números **0, 1 e
2**, cada um com sua própria fila de clientes.

O programa recebe uma sequência de eventos por meio do arquivo
`events.txt` e atualiza a situação dos caixas conforme as regras
estabelecidas.

### Eventos

  -----------------------------------------------------------------------
  Evento                              Operação
  ----------------------------------- -----------------------------------
  `C senha`                           Um cliente chega e entra na fila
                                      aberta com menos clientes.

  `A`                                 Cada caixa aberto atende o primeiro
                                      cliente de sua fila, caso exista
                                      alguém aguardando.

  `F caixa`                           Um caixa fecha e seus clientes são
                                      redistribuídos entre os caixas que
                                      continuam abertos.
  -----------------------------------------------------------------------

### Regras de funcionamento

-   O cliente que chega é direcionado à fila mais curta entre os caixas
    abertos.
-   Em caso de empate, é escolhido o caixa de menor número.
-   Quando um caixa fecha, seus clientes são redistribuídos
    individualmente, respeitando a ordem original da fila.
-   A cada redistribuição, a fila mais curta é recalculada.
-   Um caixa fechado não recebe novos clientes nem realiza atendimentos.
-   O atendimento só é realizado quando a fila do caixa possui pelo
    menos um cliente.
-   Entradas de eventos e números de caixas são verificadas antes de
    serem utilizadas.

## 🧱 Implementação

O projeto utiliza o TAD `Queue`, responsável por encapsular a estrutura
da fila e suas operações. O programa principal gerencia os três caixas,
processa os eventos e controla o estado de cada caixa.

### Estrutura da fila

A fila encadeada é composta por:

-   **Primeiro nó (`head`):** aponta para o início da fila;
-   **Último nó (`tail`):** aponta para o final da fila;
-   **Quantidade (`size`):** mantém o número de elementos armazenados;
-   **Nós (`QueueNode`):** armazenam a senha do cliente e um ponteiro
    para o próximo nó.

A estrutura mantém referências para o primeiro e o último nó. Isso
permite realizar inserções no final e remoções no início sem percorrer
toda a lista.

### Organização dos caixas em um vetor

Para facilitar o gerenciamento das três filas, foi utilizado um vetor de
ponteiros para `Queue`, alocado dinamicamente:

``` c
Queue **vetCaixa;
```

Cada posição do vetor armazena o endereço de uma fila criada por
`q_create()`:

-   `vetCaixa[0]`: fila do caixa 0;
-   `vetCaixa[1]`: fila do caixa 1;
-   `vetCaixa[2]`: fila do caixa 2.

Essa organização permite percorrer as filas com estruturas de repetição
e acessar cada uma por meio do índice correspondente ao caixa. A escolha
também deixa mais clara a relação entre os caixas e suas respectivas
filas.

### Controle do estado dos caixas

O estado dos caixas é armazenado em um vetor de inteiros:

``` c
int caixaFechado[3] = {0};
```

Cada posição corresponde ao caixa de mesmo índice. O valor `0`
representa um caixa aberto e `1` representa um caixa fechado.

Esse controle permite desconsiderar caixas fechados durante a escolha da
fila mais curta e durante o processamento dos atendimentos.

### Distribuição de clientes

A função auxiliar `fila_mais_curta()` centraliza a busca pela fila com
menos clientes entre os caixas abertos.

A função consulta a quantidade de elementos de cada fila por meio de
`q_size()`. Em caso de empate, a manutenção do primeiro índice
encontrado favorece o caixa de menor número. Caso não exista caixa
aberto, a função retorna `-1`.

### Redistribuição após o fechamento de um caixa

A função `redistribuicao_pos_fechamento()` é responsável por transferir
os clientes da fila de um caixa fechado para os caixas que continuam
abertos.

A redistribuição é feita um cliente por vez: o primeiro cliente é
removido da fila original com `q_dequeue()` e inserido na fila mais
curta, identificada por `fila_mais_curta()`. Esse processo se repete até
que a fila do caixa fechado fique vazia.

A fila de destino é recalculada a cada transferência, mantendo a regra
de distribuição equilibrada e preservando a ordem em que os clientes são
retirados da fila original.

### Impressão das filas

A função `q_print()` percorre os nós da fila utilizando um ponteiro
auxiliar e imprime as senhas armazenadas, sem remover os elementos.

Diferentemente de `q_dequeue()`, essa operação não altera o conteúdo da
fila. Assim, é possível apresentar a situação final dos caixas sem
modificar as filas durante a impressão.

## 📋 Operações do TAD Queue

  Função        Responsabilidade                                  Complexidade
  ------------- ------------------------------------------------- --------------
  `q_create`    Cria uma fila vazia.                              O(1)
  `q_enqueue`   Insere um cliente no final da fila.               O(1)
  `q_dequeue`   Remove e retorna o primeiro cliente.              O(1)
  `q_size`      Retorna a quantidade de clientes.                 O(1)
  `q_print`     Percorre e imprime os elementos sem removê-los.   O(n)
  `q_free`      Libera os nós e a estrutura da fila.              O(n)

## 📂 Estrutura do projeto

``` text
EP11-Caixas-do-Supermercado/
│
├── queue.h       # Interface do TAD Queue
├── queue.c       # Implementação da fila encadeada
├── main.c        # Gerenciamento dos caixas e processamento dos eventos
├── Makefile      # Compilação e execução do programa
└── events.txt    # Arquivo de entrada com os eventos
```

## 💻 Compilação e execução

O projeto utiliza um `Makefile` para automatizar a compilação e a
execução.

Com o GCC e o Make instalados, execute:

``` bash
make
```

O programa utiliza o arquivo `events.txt` como entrada e apresenta no
terminal o processamento dos eventos e a situação final de cada caixa.

## 🧹 Gerenciamento de memória e validações

As filas e o vetor de ponteiros são alocados dinamicamente. Ao final da
execução, cada fila é liberada com `q_free()` e, em seguida, o vetor que
armazena os ponteiros é liberado com `free()`.

O programa também verifica situações como:

-   Falha na alocação de memória;
-   Falha na criação de uma fila;
-   Número de caixa fora do intervalo válido;
-   Tentativa de fechar um caixa que já está fechado;
-   Ausência de caixas disponíveis para receber novos clientes;
-   Tentativa de atendimento em uma fila vazia ou em um caixa fechado.

A verificação de possíveis vazamentos de memória pode ser realizada com
o **Valgrind**.

## 📚 Conceitos trabalhados

-   Estruturas de dados encadeadas;
-   Tipo Abstrato de Dado (TAD);
-   Filas e princípio FIFO;
-   Ponteiros e estruturas (`struct`) em C;
-   Alocação dinâmica de memória;
-   Complexidade de algoritmos;
-   Manipulação de arquivos;
-   Modularização e encapsulamento;
-   Validação de entradas;
-   Gerenciamento de memória e Valgrind.

------------------------------------------------------------------------

**Disciplina:** Estrutura de Dados\
**Curso:** Bacharelado em Sistemas de Informação (BSI)\
**Instituição:** Instituto Federal do Espírito Santo (IFES)\
**Linguagem:** C
