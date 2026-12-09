# Versão final

## Objetivo

A versão final foi estruturada para reduzir o custo das consultas em grafos maiores. As principais mudanças são o uso de um vetor dinâmico de vértices, listas de adjacência, uma fila de prioridade baseada em min-heap e uma busca em largura reutilizável.

Esta implementação resolve o problema de acessibilidade às Unidades Básicas de Saúde (UBS) no bairro fictício Vila Nova Esperança. O bairro é representado por um grafo não direcionado, ponderado e com trechos que podem ser bloqueados ou liberados.

## Arquivos

| Arquivo | Responsabilidade |
| --- | --- |
| `main.c` | Interpretação das cargas, chamada das operações e registro de tempo e memória. |
| `grafo.h` | Estruturas de dados, cadastro, adjacências, heap, algoritmos e liberação de memória. |
| `documentacao.md` | Documentação das especificações e decisões tomadas na versão |

## Estruturas de dados

### PONTO (vértice)

```c
typedef struct PONTO
{
    bool UBS;
    char* codigo;
    int grau;
    int id;
    vizinhanca* vizinhos;
} ponto;
```

- Além do código, do indicador de `UBS` e do `id` sequencial, o vértice possui um ponteiro para sua lista de adjacência.  
- `grau` é incrementado para cada vizinho cadastrado, ele representa a quantidade de trechos incidentes cadastrados, incluindo os bloqueados.

### CIDADE (grafo)

```c
typedef struct CIDADE
{
    int qntd_pontos;
    int capacidade;
    ponto** pontos;
    trecho* trechos;
    indice_pontos* indice;
} cidade;
```

- `pontos` é um vetor dinâmico que armazena ponteiros para os vértices, na ordem de cadastro. A capacidade inicial é 8 e dobra quando necessário. 
- `id` corresponde à posição do vértice nesse vetor.

```text
cidade->pontos
    [0] -> A
    [1] -> B
    [2] -> C
```

- `cidade->pontos[id]` acessa diretamente o vértice, dispensando a reconstrução do vetor auxiliar usada na versão alternativa. O vetor contém ponteiros e sua realocação não altera os endereços dos objetos `ponto`.

### INDICE_PONTOS (índice ordenado)

```c
typedef struct INDICE_PONTOS
{
    ponto** pontos;
    int tamanho;
    int capacidade;
} indice_pontos;
```

Outro vetor dinâmico de ponteiros, organizado por código, com capacidade inicial 8 e crescimento por duplicação. Ele não duplica os objetos apontados.

- `procurar_ponto()` realiza busca binária por código. 
- `procurar_indice()` retorna o ID do ponto encontrado ou -1. 
- `inserir_indice()` encontra a posição ordenada por busca binária e desloca os ponteiros posteriores.

### TRECHO (aresta)

```c
typedef struct TRECHO
{
    bool liberado;
    ponto* pontos[2];
    int minutos;
    struct TRECHO* proximo;
} trecho;
```

Contém os dois extremos, o peso e o estado de liberação. Diferentemente da alternativa, o ponteiro para a próxima aresta está incorporado à própria estrutura, dispensando um nó externo `no_trecho`.

- `cidade->trechos` é uma lista global que mantém todos os objetos de aresta e é utilizada para sua liberação ao final do programa.

### VIZINHANCA (lista de de adjacência)

```c
struct VIZINHANCA
{
    ponto* vizinho;
    trecho* trecho;
    vizinhanca* proximo;
};
```

Cada nó de adjacência guarda o vértice vizinho, um ponteiro para o trecho compartilhado e o próximo nó.   

Para cada trecho bidirecional A--B, são criados dois nós de adjacência, mas apenas um objeto `trecho`.

```text
A.vizinhos -> [B | trecho AB] -> NULL
                   |
                   v
             trecho AB (4 min, liberado)
                   ^
                   |
B.vizinhos -> [A | trecho AB] -> NULL
```

Essa representação possibilita localizar os vizinhos percorrendo apenas os trechos relacionados ao vértice, em vez de examinar a lista global. 

Como os dois nós apontam para o mesmo trecho, modificar `liberado` afeta simultaneamente os dois sentidos.

### FILA_PRIORIDADE (min-heap)

```c
typedef struct FILA_PRIORIDADE
{
    int* vertices;
    int* posicoes;
    int* distancias;
    int tamanho;
    int capacidade;
} fila_prioridade;
```

É um min-heap binário representado em vetor:

- `vertices` IDs dos pontos atualmente no heap.
- `posicoes` posição de cada ID no heap, ou -1 quando ausente.
- `distancias` referência ao vetor de distâncias mantido pelo Dijkstra; não é uma cópia.
- `tamanho` quantidade atual de elementos.
- `capacidade` limite alocado.

O elemento da raiz possui a menor distância. Em empate, a comparação favorece o menor ID.

```text
            A(2)
           /    \
        B(5)    C(4)
        /
      D(9)

vetor do heap: [A, B, C, D]
```

Para uma posição `i`, o pai está em `(i - 1) / 2` (quando i > 0), o filho esquerdo em `2*i + 1` e o direito em `2*i + 2`, se existirem.

| Função | Responsabilidade |
| --- | --- |
| `criar_fila_prioridade()` | Aloca heap e mapa de posições. |
| `comparar_prioridades()` | Compara distância e, em empate, ID. |
| `trocar_vertices()` | Troca dois IDs e atualiza o mapa. |
| `subir_vertice()` | Restaura o heap após inserção ou redução de distância. |
| `descer_vertice()` | Restaura o heap após remover a raiz. |
| `inserir_vertice()` | Insere um vértice. |
| `remover_menor()` | Extrai o vértice de menor distância. |
| `atualizar_prioridade()` | Insere um ID ausente ou reposiciona um ID existente. |
| `liberar_fila_prioridade()` | Libera os vetores próprios e a estrutura do heap. |


## Cadastro e atualização do grafo

- `cadastrar_ponto()`

1. Verifica duplicidade pelo índice.
2. Aumenta a capacidade do vetor principal se necessário.
3. Aloca o objeto `ponto` e copia o código para uma região de `strlen(codigo) + 1` bytes.
4. Inicializa seus atributos e atribui o próximo ID.
5. Armazena o ponteiro no vetor principal e no índice ordenado.

- `cadastrar_trecho()`

1. Localiza os extremos pelo índice.
2. Rejeita pontos inexistentes, laços, pesos não positivos e duplicidades. 
3. `procurar_trecho()` percorre apenas a lista de adjacência do primeiro extremo. 
4. Um novo trecho é inserido na lista global e `adicionar_vizinho()` cria um nó de adjacência para cada sentido.

- `alagar_ou_liberar()`

1. Localiza os pontos e o trecho por meio do índice e da lista de adjacência. 
2. Modifica somente o campo `liberado` do objeto compartilhado, sem remover ou duplicar a aresta. 
3. Retorna `NAOEXISTE`, `JA` ou `OK`, conforme o caso.

## Algoritmos de busca

### Dijkstra com min-heap

- Utilizado nas consultas `TEMPO`, `ROTA` e `UBSPROX`. 
- O algoritmo usa os vetores `distancias`, `anteriores` e `visitados`, além da fila de prioridade.

1. Inicializa as distâncias em `INT_MAX`, os anteriores em -1 e visitados em falso.
2. Insere a origem no heap com distância zero.
3. Extrai o vértice de menor distância e marca-o como visitado.
4. Encerra se encontrar o destino, ou uma UBS quando estiver no modo `buscar_ubs`.
5. Percorre somente a lista de adjacência do vértice atual.
6. Ignora trechos bloqueados, vizinhos já visitados e somas que excederiam `INT_MAX`.
7. Relaxa as arestas: quando uma distância melhora, atualiza distância, anterior e prioridade do vizinho.
8. Repete até encontrar o objetivo ou esgotar o heap.

O heap elimina a seleção linear do vértice de menor distância. As adjacências eliminam a necessidade de varrer todas as arestas para cada vértice visitado.

### Busca em largura (BFS)

- `busca_em_largura()` utiliza uma fila FIFO de IDs em vetor, com índices `inicio` e `fim`, e um vetor de distâncias. Inicialmente, as distâncias são -1, indicando pontos ainda não descobertos.

A busca em largura percorre os pontos em ordem crescente de quantidade de trechos. Ao descobrir um vizinho por uma aresta liberada, define sua distância como a distância do ponto atual mais 1 e o enfileira. Cada vértice é inserido na fila no máximo uma vez.

A mesma função atende as duas consultas:

| Consulta | Inicialização | Término |
| --- | --- | --- |
| `PASSOS` | Origem específica com distância zero. | Ao retirar o destino da fila ou esgotá-la. |
| `ISOLADOS` | Todas as UBS com distância zero (`origem = -1`). | Ao esgotar a fila (`destino = -1`). |

### Exemplo de diferença entre PASSOS e TEMPO

```text
A -------- 9 min -------- C
 \                       /
  4 min --- B --- 2 min
```

- `PASSOS A C` retorna 1, pois existe trecho direto.
- `TEMPO A C` retorna 6, pois A B C é mais rápido.
- `ROTA A C` imprimi `6 A B C`.

### UBS mais próxima

- `consultar_ubsprox()` 
1. Usa Dijkstra no modo `buscar_ubs = true`. 
2. A primeira UBS extraída do heap possui distância mínima entre as unidades acessíveis, pois os pesos são positivos. 
3. O algoritmo encerra nesse momento, evitando calcular desnecessariamente todos os caminhos.
4. Se a origem for uma UBS, ela é extraída primeiro com distância zero. 
5. Se nenhuma UBS for alcançável, retorna `NENHUMA`. 
6. Em empate, o heap compara IDs, preservando a prioridade pelo menor ID entre UBS com a mesma distância.

### Identificação de isolados

- `identificar_isolados()` 
1. Chama BFS com todas as UBS como origens simultâneas. 
2. Após a busca, os pontos cuja distância continua -1 não possuem caminho por trechos liberados até uma UBS.
3. Os códigos são coletados e ordenados antes da impressão.

Se não houver nenhuma UBS cadastrada, a fila começa vazia e todos os pontos são considerados isolados. Um ponto pode ter grau maior que zero e mesmo assim estar isolado de todas as UBS.

### Reconstrução de rota

- `imprimir_rota()` reconstrói recursivamente a sequência por meio do vetor `anteriores`, usando o vetor principal de pontos. O custo temporal e a pilha de chamadas são proporcionais ao comprimento da rota.

### Ordenação dos códigos (merge sort)

- `intercalar()`  
- `merge_sort()`  
- `ordenar_codigos()`  

Ordenam os códigos dos isolados, com um vetor auxiliar de ponteiros.   

## Gerenciamento de memória

- `malloc()`, `calloc()` e `realloc()` são usados para as estruturas dinâmicas 
- `free()` libera os recursos. 
- `verificar_memoria()` encerra o programa em caso de falha nas alocações verificadas.

- `liberar_cidade()` 
1. Percorre os vértices, libera suas listas de adjacência, seus códigos e os próprios objetos. 
2. Libera cada trecho uma única vez pela lista global, o índice ordenado, o vetor principal e a cidade. 
3. Os nós de adjacência e os vetores de ponteiros não são proprietários de novas cópias dos trechos ou pontos.

## Comando implementados

| Comando | Função | Funcionalidade |
| --- | --- | --- | 
| PONTO codigo ou PONTO codigo UBS | `cadastrar_ponto()` | Cadastra um ponto, caso ponto->UBS = true, este ponto é uma UBS |
| TRECHO a b minutos | `cadastrar_trecho()` | Cadastra trecho de rua bidirecional entre a e b |
| ALAGA a b e LIBERA a b | `alagar_ou_liberar()` | Caso bool libera = true, libera trecho. Caso contrário, alaga / bloqueia|
| PASSOS a b | `consultat_caminho()` | Informa menor número de trechos de a até b via busca em largura|
| TEMPO a b | `consultat_caminho()`| Informa menor tempo de caminhada em minutos de a até b via dijkstra|
| ROTA a b | `consultat_caminho()`| Informa menor tempo de a até b com a sequência de pontos necessários |
| UBSPROX a | `consultar_ubsprox()` | Responde o código da UBS mais próxima e quantos minutos até ela via dijkstra |
| ISOLADOS | `identificar_isolados()` | Identifica a quantidade e códigos de pontos sem acesso a UBS |

## Comparação com a alternativa

| Aspecto | Alternativa | Final |
| --- | --- | --- |
| Armazenamento de vértices | Lista encadeada | Vetor dinâmico |
| Índice por código | Vetor ordenado e busca binária | Vetor ordenado e busca binária |
| Armazenamento de arestas | Lista com nós externos | Lista global integrada aos trechos |
| Descoberta de vizinhos | Varredura global | Listas de adjacência |
| Acesso por ID nas consultas | Vetor auxiliar reconstruído | Vetor principal permanente |
| Seleção em Dijkstra | Varredura linear | Min-heap com mapa de posições |
| PASSOS | Dijkstra com peso 1 | Busca em largura |
| ISOLADOS | Busca em largura com varredura global | Busca em largura por adjacências |
| UBSPROX | Busca completa e seleção posterior | Encerramento na primeira UBS extraída |
| Armazenamento do código | Buffer recebido do leitor | Cópia de tamanho necessário |

## Resultados registrados

| Carga | Tempo registrado (ms) | Memória residente (MiB) |
| --- | ---: | ---: |
| 1.000 | Final | 104,07 | 2,21 |
| 5.000 | Final | 772,66 | 3,38 |
| 20.000 | Final | 2.291,33 | 7,41 |
| 50.000 | Final | 8.551,16 | 15,77 |

## Considerações 

O principal ganho arquitetural desta versão é a combinação de acesso direto por ID, adjacências e estruturas de busca especializadas. A BFS resolve consultas de custo unitário de forma linear, enquanto o heap melhora a seleção dos vértices nas consultas ponderadas. O índice por código permanece ordenado, oferecendo buscas eficientes, mas mantendo um custo linear de inserção no pior caso.

---

[Voltar ao README principal](../README.md) | [Consultar a versão alternativa](../alternativa/README.md)
