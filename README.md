# Problema 3 - Quando chove, por onde se chega à UBS?

> Integrantes: Adler Gadioli e João Guilherme Fraga

Projeto acadêmico do curso de Ciência da Computação que representa o bairro fictício Vila Nova Esperança, no Distrito Federal, por meio de um grafo.  

O sistema permite cadastrar pontos e trechos, bloquear ou liberar ruas, consultar caminhos entre pontos, encontrar uma UBS próxima e identificar pontos sem acesso a qualquer UBS. O repositório contém duas implementações da mesma proposta, **`alternativa/`** e **`final/`**.

## Especficações

- **Linguagem:**   
    C  

- **Compilador sugerido:**   
    GCC (GNU Compiler Collection).  

- **Bibliotecas:**   
    `stdio.h`, `stdlib.h`, `stdbool.h`, `string.h`, `limits.h`, `ctype.h`, `time.h`, `sys/stat.h` e `errno.h`.  

- **Implementações próprias:**   
    listas encadeadas, vetores dinâmicos, índice ordenado com busca binária, listas de adjacência, fila, heap mínimo, busca em largura, Dijkstra e merge sort. Não são utilizadas bibliotecas externas para essas estruturas.


## Estrutura do repositório

```text
├── README.md
├── executar.txt                  
├── alternativa/
│   ├── main.c
│   └── grafo.h
├── final/
│   ├── main.c
│   └── grafo.h
├── medicoes/
│   └── medicao.csv               
└── cargas/
    ├── carga_01000.txt
    ├── carga_05000.txt
    ├── carga_20000.txt
    └── carga_50000.txt
```

## Estruturas de dados

| Aspecto | alternativa | final |
| --- | --- | --- |
| Armazenamento de vértices | **Lista simplesmente encadeada** `lista_pontos` e `no_ponto` | **Vetor dinâmico** `ponto** pontos`, com capacidade duplicada por `realloc` |
| Armazenamento de arestas | **Lista global simplesmente encadeada** `lista_trechos` e `no_trecho` | **Lista global de `trecho`** e **listas de adjacência** por vértice `vizinhanca` |
| Acesso por ID | Vetor auxiliar montado para consultas de caminhos e busca em largura | Acesso direto por índice: `cidade->pontos[id]` |
| Consulta por código | Índice de ponteiros ordenado alfabeticamente e **busca binária** | Índice de ponteiros ordenado alfabeticamente e **busca binária** |
| Inserção no índice ordenado | Busca da posição e deslocamento de ponteiros | Busca da posição e deslocamento de ponteiros |
| Localização de vizinhos | Varredura **de todas as arestas** durante a expansão de cada vértice | Percurso **apenas da lista de vizinhos** do vértice atual |
| `PASSOS` | Dijkstra com peso unitário | Busca em largura |
| `TEMPO` e `ROTA` | Dijkstra com seleção linear da menor distância | Dijkstra com **fila de prioridade em heap mínimo**, incluindo atualização de prioridade |
| `UBSPROX` | Dijkstra e busca posterior da UBS alcançável de menor tempo | Dijkstra interrompido quando a primeira UBS é retirada do heap |
| `ISOLADOS` | Busca em largura iniciada em todas as UBS e varredura global de arestas | Busca em largura iniciada em todas as UBS, percorrendo listas de adjacência |
| Ordenação de códigos dos isolados | Merge sort | Merge sort |

### Versão alternativa

A estrutura `cidade` contém uma lista encadeada de pontos e outra de trechos.  
Cada trecho armazena ponteiros para seus dois extremos, seu peso em minutos e seu estado de liberação.  
Para descobrir os vizinhos de um ponto durante o Dijkstra ou a busca em largura, a implementação percorre a **lista completa de trechos** e verifica quais estão conectados ao vértice atual.

Esse modelo é simples, mas, quando o grafo cresce, repete muitas inspeções de arestas. A seleção do próximo vértice no Dijkstra também é feita por busca linear no vetor de distâncias.

### Versão final

A versão final armazena os vértices em um **vetor dinâmico**, preservando um `id` estável para acesso direto.  
Cada ponto possui uma lista `vizinhos`, cujos nós referenciam o ponto adjacente e o respectivo trecho.  
Cada rua é registrada uma vez como `trecho` e aparece nas listas de adjacência de seus dois extremos, pois o grafo é não direcionado.

A principal melhoria é que as consultas deixam de percorrer todas as ruas para identificar os vizinhos do vértice atual. Além disso, o Dijkstra utiliza um **heap mínimo** (`fila_prioridade`) com vetores de vértices, posições e distâncias, reduzindo o custo de seleção e atualização de prioridades. A consulta `PASSOS` passa a usar busca em largura, dispensando Dijkstra para pesos unitários.

## Arquivo de medições
Cada execução registra uma linha no arquivo `medicoes/medicao.csv` com as colunas:

```text
Arquivo | Versao | Execucao | Tempo_ms | Memoria_MB
```

### Resultados registrados

| Carga | Versão | Tempo registrado (ms) | Memória registrada (MB) |
| --- | --- | ---: | ---: |
| 1.000 | Alternativa | 2.616,83 | 2,3 |
| 5.000 | Alternativa | 96.814,72 | 3,46 |
| 20.000 | Alternativa | NAO_TERMINOU | NAO_TERMINOU |
| 50.000 | Alternativa | NAO_TERMINOU | NAO_TERMINOU |
| 1.000 | Final | 104,07 | 2,21 |
| 5.000 | Final | 772,66 | 3,38 |
| 20.000 | Final | 2.291,33 | 7,41 |
| 50.000 | Final | 8.551,16 | 15,77 |

### Metodologia de medição

#### Tempo

- **Alternativa:** chama `clock()` antes do processamento do arquivo e calcula `(fim - inicio) / CLOCKS_PER_SEC * 1000`. 

- **Final:** chama `clock_gettime(CLOCK_MONOTONIC, ...)` antes de abrir a carga e mede a diferença entre os instantes inicial e final em milissegundos. 

#### Memória

Ambas as versões utilizam a função `obter_memoria_mb()`, que:

1. Abre `/proc/self/status` no Linux.
2. Procura a linha iniciada por `VmRSS:`.
3. Lê o valor de memória residente em **kB**.
4. Divide o valor por `1024.0` e registra o resultado na coluna `Memoria_MB`.

## Compilação e execução

Execute os comandos **a partir da raiz do repositório**:

Ambas as versões solicitam o nome do arquivo de carga. Ao aparecer `->`, informe o caminho, por exemplo `cargas/carga_01000.txt`. 

- Windows  
```bash
# Compile as duas versões
gcc alternativa/main.c -o alternativa.exe
gcc final/main.c -o final.exe

# Execute
./alternativa.exe 
./final.exe
```

É possível passar o caminho pela entrada padrão:

```bash
"cargas/carga_01000.txt" | ./alternativa.exe
"cargas/carga_01000.txt" | ./final.exe
```

Executar todas as cargas:

```bash
#Alternativa
gcc alternativa/main.c -o alternativa.exe
"cargas/carga_01000.txt" | ./alternativa.exe
"cargas/carga_05000.txt" | ./alternativa.exe
"cargas/carga_20000.txt" | ./alternativa.exe
"cargas/carga_50000.txt" | ./alternativa.exe

#Final
gcc final/main.c -o final.exe
"cargas/carga_01000.txt" | ./final.exe
"cargas/carga_05000.txt" | ./final.exe
"cargas/carga_20000.txt" | ./final.exe
"cargas/carga_50000.txt" | ./final.exe
```

- Linux

```bash
# Compile as duas versões
gcc alternativa/main.c -o alternativa
gcc final/main.c -o final

# Execute
./alternativa
./final
```

Executar todas as cargas:

```bash
#Alternativa
gcc alternativa/main.c -o alternativa
printf 'cargas/carga_01000.txt\n' | ./alternativa
printf 'cargas/carga_05000.txt\n' | ./alternativa
printf 'cargas/carga_20000.txt\n' | ./alternativa
printf 'cargas/carga_50000.txt\n' | ./alternativa

#Final
gcc final/main.c -o final
printf 'cargas/carga_01000.txt\n' | ./final
printf 'cargas/carga_05000.txt\n' | ./final
printf 'cargas/carga_20000.txt\n' | ./final
printf 'cargas/carga_50000.txt\n' | ./final
```

---

[Consultar versão alternativa](/alternativa/documentacao.md) | [Consultar a versão final](/final/documentacao.md)
