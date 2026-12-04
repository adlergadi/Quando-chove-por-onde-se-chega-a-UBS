# Problema 3 – Quando chove, por onde se chega à UBS?

Projeto acadêmico do curso de Ciência da Computação que representa o bairro fictício Vila Nova Esperança, no Distrito Federal, por meio de um grafo. O sistema tem como objetivo consultar caminhos entre pontos do bairro e Unidades Básicas de Saúde (UBS), considerando o tempo de caminhada e a situação dos trechos de rua, que podem ser bloqueados por alagamentos ou liberados posteriormente.

> Integrantes: Adler Gadioli e João Guilherme Fraga

## Linguagem e tecnologias

- **Linguagem:** C.
- **Bibliotecas padrão:** `stdio.h`, `stdlib.h`, `stdbool.h`, `string.h` e `limits.h`.
- Estruturas de dados e algoritmos implementados manualmente, com ponteiros e alocação dinâmica de memória.

## Estrutura de dados

A implementação atual utiliza um grafo não direcionado e ponderado, composto por duas listas simplesmente encadeadas:

`Grafo`
Armazena a quantidade de vértices cadastrados e os ponteiros para as listas simplesmente encadeadas de vértices e arestas.

`Vértices`  
Representam os pontos do bairro, identificados por código, com indicação de UBS e um campo destinado ao armazenamento do grau do vértice, que será utilizado na identificação de pontos isolados.

`Arestas`  
Representam trechos de rua bidirecionais, armazenando ponteiros para os dois vértices, o tempo de caminhada em minutos e o estado de liberação do trecho.

`Vetores auxiliares`  
Associam os vértices a índices e armazenam distâncias, predecessores e estados de visita durante a execução de Dijkstra.

O algoritmo de Dijkstra utiliza seleção linear do próximo vértice e percorre a lista de arestas para localizar os vizinhos. Para calcular o menor número de trechos, utiliza peso unitário; para calcular o menor tempo, utiliza o peso original de cada aresta. Trechos alagados são desconsiderados nas consultas de caminho.

## Estrutura prevista para a entrega

Conforme o enunciado, a raiz do repositório deverá seguir esta organização (ainda não confirmada nos arquivos disponíveis):

```text
.
├── README.md
├── executar.txt
├── alternativa/
    └── grafo.h
    └── main.c
```

## Funcionalidades e etapa atual

**Status em 03/12/2026:** em desenvolvimento, com a modelagem do grafo e as rotinas de menor caminho presentes no código, ainda em fase de integração e validação.

| Função | Funcionalidade |
| --- | --- |
| `PONTO` | Cadastrar um ponto comum ou uma UBS. |
| `TRECHO` | Cadastrar um trecho entre dois pontos. | 
| `ALAGA OU LIBERA` | Bloquear ou restabelecer a passagem em um trecho.  |
| `PASSOS` | Consultar o menor número de trechos. |
| `TEMPO` | Consultar o menor tempo de caminhada. | 
| `ROTA` | Exibir o menor tempo e os pontos do caminho. | 


## Compilação 

Com `main.c` e `grafo.h` na mesma pasta:

```bash
gcc main.c -o teste
./teste
```