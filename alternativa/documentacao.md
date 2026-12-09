# Versão alternativa

## Objetivo

A versão alternativa serve como referência para a comparação com a implementação final. Ela utiliza listas simplesmente encadeadas como estrutura principal, um índice auxiliar ordenado para localizar pontos e algoritmos de busca que percorrem a lista global de trechos.

## Arquivos

| Arquivo | Responsabilidade |
| --- | --- |
| `main.c` | Leitura da carga, interpretação dos comandos, chamada das operações e registro das medições |
| `grafo.h` | Definição das estruturas, gerenciamento do grafo, buscas, ordenação e liberação de memória |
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
} ponto;
```

- `UBS` indica se o ponto representa uma unidade de saúde.
- `codigo` identificação textual do ponto.
- `grau` indica quantas conexões o vértice faz, campo inicializado com zero;
- `id` identificador numérico sequencial, atribuído na ordem de cadastro, usado para acessar os vetores    auxiliares.

### Lista encadeada de pontos

- `no_ponto` contém um ponteiro para um `ponto` e outro para o próximo nó;
- `lista_pontos` mantém os ponteiros `inicio`, `fim` e `indice`.

```text
inicio -> [ponto A | prox] -> [ponto B | prox] -> [ponto C | NULL]
                                                  ^
                                                 fim
```

O ponteiro para o final permite anexar um nó à lista em O(1), desconsiderando a manutenção do índice ordenado. A lista preserva a ordem de cadastro.

### TRECHO (aresta)

```c
typedef struct TRECHO
{
    bool liberado;
    ponto* pontos[2];
    int minutos;
} trecho;
```

Cada trecho contém os dois extremos, o tempo de caminhada e o estado de liberação. 

- `no_trecho` armazena um ponteiro para a aresta e para o próximo nó; 
- `lista_trechos` mantém início e fim. Todos os trechos ficam em uma única lista global, independentemente dos vértices aos quais pertencem.

```text
lista_trechos
    |
    v
[A--B, 4 min] -> [B--C, 2 min] -> [A--C, 9 min] -> NULL
```

Para encontrar os vizinhos de A, é necessário percorrer essa lista inteira e verificar quais arestas contêm A. Os trechos bloqueados são ignorados nas buscas, mas permanecem cadastrados.

### INDICE_PONTOS (índice ordenado)

```c
typedef struct INDICE_PONTOS
{
    ponto** pontos;
    int tamanho;
    int capacidade;
} indice_pontos;
```

O índice é um vetor dinâmico de ponteiros ordenado pelo código. Ele não duplica os objetos `ponto`.

- `criar_indice()` inicializa a capacidade em 8.
- `procurar_ponto()` localiza um código.
- `inserir_indice()` encontra a posição por busca binária e desloca os elementos seguintes. 
- `procurar_indice()` retorna o `id` do ponto localizado ou -1.

O índice ordenado por código é diferente do vetor auxiliar ordenado por ID. Por exemplo, se C, A e B forem cadastrados nessa ordem:

```text
Lista de cadastro: C(id=0) -> A(id=1) -> B(id=2)
Índice por código: [A(id=1), B(id=2), C(id=0)]
Vetor auxiliar:    [C(id=0), A(id=1), B(id=2)]
```

### CIDADE (grafo)

```c
typedef struct CIDADE
{
    unsigned qntd_pontos;
    lista_pontos* pontos;
    lista_trechos* trechos;
} cidade;
```

A cidade centraliza a quantidade de vértices e as duas listas.

#### Cadastro e atualização do grafo

- `cadastrar_ponto()`

1. Consulta o índice para rejeitar códigos duplicados.
2. Aloca o nó da lista e o objeto `ponto`.
3. Registra código, indicador de UBS e ID sequencial.
4. Anexa o nó ao fim da lista.
5. Insere o ponteiro no índice ordenado e incrementa a quantidade de pontos.

O código recebido é armazenado diretamente no ponto, sem cópia. O `main.c` mantém esse buffer vivo após o cadastro e aloca outro para a próxima operação.

- `cadastrar_trecho()`

1. Localiza os extremos por busca binária.
2. Valida sua existência.
3. Rejeita peso não positivo e laços.
4. Percorre a lista global para verificar duplicidade e insere um novo trecho inicialmente liberado.

A duplicidade é verificada nos dois sentidos.

- `alagar_ou_liberar()`

1. Percorre a lista global, comparando os códigos dos extremos nos dois sentidos. 
2. Retorna `OK` se alterar o estado.
3. Retorna`JA` se já estiver no estado solicitado.
4. Retorna `NAOEXISTE` se não encontrar o trecho.

## Algoritmos de busca

### Vetores auxiliares

| Vetor | Função |
| --- | --- |
| `vetor_pontos` | Vetor em ordem de cadastro que permite acesso pelo indice.| 
| `distancias` | Melhor distância conhecida da origem até cada vértice. |
| `anteriores` | ID do predecessor no caminho encontrado. |
| `visitados` | Indica se o vértice já teve sua distância consolidada. |

- `criar_vetor_pontos()` Percorre a lista de pontos e monta um vetor em ordem de cadastro, permitindo acesso direto ao vértice pelo ID durante as consultas. Esse vetor é reconstruído quando necessário.

### Dijkstra com seleção linear

- `procurar_menor_distancia()` Percorre o vetor de distâncias para selecionar o vértice não visitado de menor distância finita.

- `buscar_vizinho()` Identifica se um trecho liberado conecta o vértice atual a outro ponto.

#### Funcionamento de `dijkstra()`:

1. Inicializar as distâncias em `INT_MAX`, os anteriores em -1 e os visitados em falso.
2. Definir a distância da origem como zero.
3. Selecionar linearmente o vértice alcançável de menor distância ainda não visitado.
4. Marcá-lo como visitado; interromper se ele for o destino.
5. Percorrer toda a lista de trechos e identificar seus vizinhos acessíveis.
6. Relaxar as arestas: atualizar distância e predecessor quando encontrar um caminho menor, verificando antes o limite de `INT_MAX`.
7. Repetir até atingir o destino ou esgotar os vértices alcançáveis.

- `contar_passos` determina o peso: 1 para `PASSOS` ou os minutos do trecho para `TEMPO`, `ROTA` e `UBSPROX`.

**Exemplo:**  
``` text
#Trechos
A--B (4), B--C (2), A--C (9)
``` 
- De A para C, o menor tempo é 6 minutos pelo caminho A B C; 
- O menor número de trechos é 1 pelo caminho direto A C. 
- Se A--C estiver bloqueado, o menor número de trechos passa a ser 2.

### Reconstrução da rota

- `imprimir_rota()` 
1. Segue recursivamente os anteriores, do destino até a origem. 
2. Na volta da recursão, imprime os códigos na ordem correta. 
3. O custo é proporcional à quantidade de vértices na rota.
4. A pilha de chamadas também cresce com seu comprimento.

### UBS mais próxima

- `consultar_ubsprox()` 
1. Verifica a origem, retorna distância zero quando ela própria é UBS e, nos demais casos, executa Dijkstra sem destino específico. 
2. Percorre o vetor de pontos para selecionar a UBS alcançável de menor distância. 
3. Em empate, mantém a primeira encontrada na ordem de cadastro. 
4. Se não houver UBS acessível, imprime `NENHUMA`.

### Identificação de isolados por busca em largura

- `identificar_isolados()`
1. Inicia uma busca em largura com todas as UBS simultaneamente. 
2. Usa uma fila FIFO de IDs em vetor, um vetor de visitados e o vetor auxiliar de pontos. 
3. Cada vértice é enfileirado no máximo uma vez, mas a lista global de trechos é percorrida para descobrir seus vizinhos.
4. Os pontos não visitados ao final não possuem caminho por trechos liberados até nenhuma UBS. 
5. Os pontos são coletados, ordenados e impressos. 
6. Se não existir UBS cadastrada, todos os pontos são considerados isolados.

### Ordenação dos códigos (merge sort)

- `intercalar()`  
- `merge_sort()`  
- `ordenar_codigos()`  

Ordenam os códigos dos isolados, com um vetor auxiliar de ponteiros.   

## Gerenciamento de memória

- `malloc()`, `calloc()`, `realloc()` são usados para as estruturas dinâmicas 
- `free()` libera os recursos. 
- `verificar_memoria()` encerra a execução quando detecta falha de alocação nas rotinas que a utilizam.

- `liberar_cidade()` libera objetos de trecho, nós da lista de trechos, códigos dos pontos, objetos de ponto, nós da lista de pontos, índice e estruturas principais. Os vetores de consulta são liberados ao fim das operações.

## Comandos implementados

| Comando | Função | Funcionalidade |
| --- | --- | --- | 
| PONTO codigo ou PONTO codigo UBS | `cadastrar_ponto()` | Cadastra um ponto, caso ponto->UBS = true, este ponto é uma UBS |
| TRECHO a b minutos | `cadastrar_trecho()` | Cadastra trecho de rua bidirecional entre a e b |
| ALAGA a b e LIBERA a b | `alagar_ou_liberar()` | Caso bool libera = true, libera trecho. Caso contrário, alaga / bloqueia|
| PASSOS a b | `consultat_caminho()` | Informa menor número de trechos de a até b |
| TEMPO a b | `consultat_caminho()`| Informa menor tempo de caminhada em minutos de a até b |
| ROTA a b | `consultat_caminho()`| Informa menor tempo de a até b com a sequência de pontos necessários |
| UBSPROX a | `consultar_ubsprox()` | Responde o código da UBS mais próxima e quantos minutos até ela |
| ISOLADOS | `identificar_isolados()` | Identifica a quantidade e códigos de pontos sem acesso a UBS |

## Resultados registrados

| Carga | Versão | Tempo registrado (ms) | Memória registrada (MB) |
| --- | --- | ---: | ---: |
| 1.000 | Alternativa | 2.616,83 | 2,3 |
| 5.000 | Alternativa | 96.814,72 | 3,46 |
| 20.000 | Alternativa | NAO_TERMINOU | NAO_TERMINOU |
| 50.000 | Alternativa | NAO_TERMINOU | NAO_TERMINOU |

## Considerações

A vantagem desta versão é a simplicidade estrutural das listas e a centralização das arestas. Sua principal desvantagem é o custo de localizar vizinhos e de escolher o próximo vértice em Dijkstra. A versão final preserva o modelo do problema, mas substitui esses mecanismos por estruturas mais adequadas às consultas de caminhos.

---

[Voltar ao README principal](../README.md) | [Consultar a versão final](../final/documentacao.md)
