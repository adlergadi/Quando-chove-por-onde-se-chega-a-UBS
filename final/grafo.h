#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>
  
typedef struct VIZINHANCA vizinhanca;

typedef struct PONTO
{ 
  bool UBS;
  char* codigo;
  int grau;
  int id;
  vizinhanca* vizinhos;
} ponto;

typedef struct INDICE_PONTOS
{
	ponto** pontos;
	int tamanho;
	int capacidade;
} indice_pontos;


typedef struct TRECHO
{
  bool liberado;
  ponto* pontos[2];
  int minutos;
  struct TRECHO* proximo;
} trecho;

struct VIZINHANCA
{
  ponto* vizinho;
  trecho* trecho;
  vizinhanca* proximo;
};

typedef struct CIDADE
{
  int qntd_pontos;
  int capacidade;
  ponto** pontos;
  trecho* trechos;
	indice_pontos* indice;
} cidade;

typedef struct FILA_PRIORIDADE
{
	int* vertices;
	int* posicoes;
	int* distancias;
	int tamanho;
	int capacidade;
} fila_prioridade;


void verificar_memoria(bool alocado)
{
  if (!alocado)
  {
    printf("Erro ao alocar memoria.\n");
    exit(EXIT_FAILURE);
  }
}

indice_pontos* criar_indice(void)
{
	indice_pontos* indice = malloc(sizeof(indice_pontos));
	verificar_memoria(indice != NULL);

	indice->tamanho = 0;
	indice->capacidade = 8;

	indice->pontos = malloc(indice->capacidade * sizeof(ponto*));
	verificar_memoria(indice->pontos != NULL);

	return indice;
}

ponto* procurar_ponto(indice_pontos* indice, const char* codigo)
{
	int inicio = 0;
	int fim = indice->tamanho - 1;

	while (inicio <= fim)
	{
		int meio = inicio + (fim - inicio) / 2;

		int comparacao = strcmp(indice->pontos[meio]->codigo,codigo);

		if (comparacao == 0)
			return indice->pontos[meio];

		if (comparacao < 0)
			inicio = meio + 1;
		else
			fim = meio - 1;
	}

	return NULL;
}

void inserir_indice(indice_pontos* indice, ponto* novo_ponto)
{
	if (indice->tamanho == indice->capacidade)
	{
		if (indice->capacidade > INT_MAX / 2)
			exit(EXIT_FAILURE);

		int nova_capacidade = indice->capacidade * 2;

		ponto** novo_vetor = realloc(indice->pontos, nova_capacidade * sizeof(ponto*));

		verificar_memoria(novo_vetor != NULL);

		indice->pontos = novo_vetor;
		indice->capacidade = nova_capacidade;
	}

	int inicio = 0;
	int fim = indice->tamanho;

	while (inicio < fim)
	{
		int meio = inicio + (fim - inicio) / 2;

		if (strcmp(indice->pontos[meio]->codigo, novo_ponto->codigo) < 0)
			inicio = meio + 1;
		else
			fim = meio;
	}

	for (int i = indice->tamanho; i > inicio; i--)
		indice->pontos[i] = indice->pontos[i - 1];

	indice->pontos[inicio] = novo_ponto;
	indice->tamanho++;
}

void liberar_indice(indice_pontos* indice)
{
	free(indice->pontos);
	free(indice);
}

cidade* criar_cidade(void)
{
  cidade* grafo = (cidade*)malloc(sizeof(cidade));

  verificar_memoria(grafo != NULL);

  grafo->qntd_pontos = 0;
  grafo->capacidade = 8;
  grafo->trechos = NULL;
  
	grafo->pontos = (ponto**)malloc(grafo->capacidade * sizeof(ponto*));
  verificar_memoria(grafo->pontos != NULL);

	grafo->indice = criar_indice();

  return grafo;
}

int procurar_indice(cidade* cidade, const char* codigo)
{
  ponto* encontrado = procurar_ponto(cidade->indice, codigo);

	if (encontrado == NULL)
		return -1;

	return encontrado->id;
}

void cadastrar_ponto(cidade* cidade, char* codigo, bool se_eh_UBS)
{
  if (procurar_indice(cidade, codigo) != -1)
  {
    printf("DUPLICADO\n");
    return;
  }

  if (cidade->qntd_pontos == cidade->capacidade)
  {
    if (cidade->capacidade > INT_MAX / 2)
    {
      printf("Capacidade excedida.\n");
      exit(EXIT_FAILURE);
    }

    int nova_capacidade = cidade->capacidade * 2;

    ponto** novo_vetor = (ponto**)realloc(cidade->pontos, nova_capacidade * sizeof(ponto*));
    verificar_memoria(novo_vetor != NULL);

    cidade->pontos = novo_vetor;
    cidade->capacidade = nova_capacidade;
  }

  ponto* novo_ponto = (ponto*)malloc(sizeof(ponto));
  verificar_memoria(novo_ponto != NULL);

  novo_ponto->codigo = (char*)malloc(strlen(codigo) + 1);
  verificar_memoria(novo_ponto->codigo != NULL);

  strcpy(novo_ponto->codigo, codigo);

  novo_ponto->UBS = se_eh_UBS;
  novo_ponto->grau = 0;
  novo_ponto->id = cidade->qntd_pontos;
  novo_ponto->vizinhos = NULL;

  cidade->pontos[cidade->qntd_pontos++] = novo_ponto;
	inserir_indice(cidade->indice, novo_ponto);

  printf("OK\n");
}

trecho* procurar_trecho(ponto* a, ponto* b)
{
  for (vizinhanca* ponto = a->vizinhos; ponto != NULL; ponto = ponto->proximo)
  {
    if (ponto->vizinho == b)
      return ponto->trecho;
  }

  return NULL;
}

void adicionar_vizinho(ponto* origem, ponto* vizinho, trecho* trecho)
{
  vizinhanca* ponto = malloc(sizeof(vizinhanca));
  verificar_memoria(ponto != NULL);

  ponto->vizinho = vizinho;
  ponto->trecho = trecho;
  ponto->proximo = origem->vizinhos;

  origem->vizinhos = ponto;
  origem->grau++;
}

void cadastrar_trecho(cidade* cidade, const char* ponto_a, const char* ponto_b, int minutos)
{
	int a = procurar_indice(cidade, ponto_a);
	int b = procurar_indice(cidade, ponto_b);

	if (a == -1 || b == -1)
	{
		printf("NAOEXISTE\n");
		return;
	}

	if (minutos <= 0 || a == b)
	{
		printf("INVALIDO\n");
		return;
	}

	ponto* pa = cidade->pontos[a];
	ponto* pb = cidade->pontos[b];
	
	if (procurar_trecho(pa, pb) != NULL)
	{
		printf("DUPLICADO\n");
		return;
	}

	trecho* novo_trecho = malloc(sizeof(trecho));
	verificar_memoria(novo_trecho != NULL);

	novo_trecho->pontos[0] = pa;
	novo_trecho->pontos[1] = pb;
	novo_trecho->minutos = minutos;
	novo_trecho->liberado = true;

	novo_trecho->proximo = cidade->trechos;
	cidade->trechos = novo_trecho;

	adicionar_vizinho(pa, pb, novo_trecho);
	adicionar_vizinho(pb, pa, novo_trecho);

	printf("OK\n");
}

void alagar_ou_liberar(cidade* cidade, char* ponto_a, char* ponto_b, bool libera)
{
	int a = procurar_indice(cidade, ponto_a);
	int b = procurar_indice(cidade, ponto_b);
	
	if (a == -1 || b == -1)
	{
		printf("NAOEXISTE\n");
		return;
	}
	
	trecho* trecho = procurar_trecho(cidade->pontos[a], cidade->pontos[b]);
	
	if (trecho == NULL)
		printf("NAOEXISTE\n");
	else if (trecho->liberado == libera)
		printf("JA\n");
	else
	{
		trecho->liberado = libera;
		printf("OK\n");
	}
}

void liberar_cidade(cidade* cidade)
{
	for (int i = 0; i < cidade->qntd_pontos; i++)
	{
		ponto* ponto = cidade->pontos[i];

		while (ponto->vizinhos != NULL)
		{
			vizinhanca* vizinho = ponto->vizinhos;
			ponto->vizinhos = vizinho->proximo;

			free(vizinho);
		}

		free(ponto->codigo);
		free(ponto);
	}

	while (cidade->trechos != NULL)
	{
		trecho* trecho = cidade->trechos;
		cidade->trechos = trecho->proximo;

		free(trecho);
	}

	liberar_indice(cidade->indice);

	free(cidade->pontos);
	free(cidade);
}

// Cria e inicializa o Min Heap
fila_prioridade* criar_fila_prioridade(int capacidade, int* distancias)
{
	fila_prioridade* heap = malloc(sizeof(fila_prioridade));
	verificar_memoria(heap != NULL);

	heap->vertices = malloc(capacidade * sizeof(int));
	verificar_memoria(heap->vertices != NULL);

	heap->posicoes = malloc(capacidade * sizeof(int));
	verificar_memoria(heap->posicoes != NULL);

	heap->distancias = distancias;
	heap->tamanho = 0;
	heap->capacidade = capacidade;

	for (int i = 0; i < capacidade; i++)
		heap->posicoes[i] = -1;

	return heap;
}

// Compara as prioridades de dois elementos
bool comparar_prioridades(fila_prioridade* heap, int a, int b)
{
	int vertice_a = heap->vertices[a];
	int vertice_b = heap->vertices[b];

	int distancia_a = heap->distancias[vertice_a];
	int distancia_b = heap->distancias[vertice_b];

	if (distancia_a == distancia_b)
		return vertice_a < vertice_b;

	return distancia_a < distancia_b;
}

// Troca dois elementos e atualiza suas posições
void trocar_vertices(fila_prioridade* heap, int a, int b)
{
	int aux = heap->vertices[a];

	heap->vertices[a] = heap->vertices[b];
	heap->vertices[b] = aux;

	heap->posicoes[heap->vertices[a]] = a;
	heap->posicoes[heap->vertices[b]] = b;
}

// Reorganiza o Heap de baixo para cima
void subir_vertice(fila_prioridade* heap, int indice)
{
	while (indice > 0)
	{
		int pai = (indice - 1) / 2;

		if (!comparar_prioridades(heap, indice, pai))
			break;

		trocar_vertices(heap, indice, pai);

		indice = pai;
	}
}

// Reorganiza o Heap de cima para baixo
void descer_vertice(fila_prioridade* heap, int indice)
{
	while (indice < heap->tamanho / 2)
	{
		int menor = indice;
		int esquerda = 2 * indice + 1;
		int direita = 2 * indice + 2;

		if (esquerda < heap->tamanho && comparar_prioridades(heap, esquerda, menor))
			menor = esquerda;

		if (direita < heap->tamanho && comparar_prioridades(heap, direita, menor))
			menor = direita;

		if (menor == indice)
			break;

		trocar_vertices(heap, indice, menor);

		indice = menor;
	}
}

void inserir_vertice(fila_prioridade* heap, int vertice)
{
	if (heap->tamanho == heap->capacidade)
	{
		printf("Heap cheio.\n");
		exit(EXIT_FAILURE);
	}

	int indice = heap->tamanho++;

	heap->vertices[indice] = vertice;
	heap->posicoes[vertice] = indice;

	subir_vertice(heap, indice);
}

// Remove e retorna o vértice de menor distância
int remover_menor(fila_prioridade* heap)
{
	if (heap->tamanho == 0)
		return -1;

	int menor = heap->vertices[0];

	heap->posicoes[menor] = -1;
	heap->tamanho--;

	if (heap->tamanho > 0)
	{
		heap->vertices[0] = heap->vertices[heap->tamanho];
		heap->posicoes[heap->vertices[0]] = 0;

		descer_vertice(heap, 0);
	}

	return menor;
}

// Insere ou atualiza um vértice cuja distância diminuiu
void atualizar_prioridade(fila_prioridade* heap, int vertice)
{
	int posicao = heap->posicoes[vertice];

	if (posicao == -1)
		inserir_vertice(heap, vertice);
	else
		subir_vertice(heap, posicao);
}

void liberar_fila_prioridade(fila_prioridade* heap)
{
	free(heap->vertices);
	free(heap->posicoes);
	free(heap);
}

// Algoritmo de Dijkstra utilizando Min Heap
int dijkstra(
	cidade* cidade,
	int* anteriores,
	int* distancias,
	int origem,
	int destino,
	bool buscar_ubs)
{
	int qntd_p = cidade->qntd_pontos;

	if (origem < 0 || origem >= qntd_p)
			return -1;

	bool* visitados = calloc(qntd_p, sizeof(bool));
	verificar_memoria(visitados != NULL);

	// Inicialização dos vetores
	for (int i = 0; i < qntd_p; i++)
	{
			anteriores[i] = -1;
			distancias[i] = INT_MAX;
	}

	fila_prioridade* heap = criar_fila_prioridade(qntd_p, distancias);

	distancias[origem] = 0;
	inserir_vertice(heap, origem);

	int menor = -1;

	while (heap->tamanho > 0)
	{
		int i_ponto = remover_menor(heap);

		visitados[i_ponto] = true;

		// Verifica se encontrou o destino ou uma UBS
		if (i_ponto == destino || (buscar_ubs && cidade->pontos[i_ponto]->UBS))
		{
			menor = i_ponto;
			break;
		}

		// Percorre os vizinhos do vértice atual
		for (vizinhanca* atual = cidade->pontos[i_ponto]->vizinhos;
			atual != NULL;
			atual = atual->proximo)
		{
			if (!atual->trecho->liberado)
				continue;

			int i_vizinho = atual->vizinho->id;
			int minutos = atual->trecho->minutos;

			if (visitados[i_vizinho])
				continue;

			// Previne overflow na soma das distâncias
			if (distancias[i_ponto] > INT_MAX - minutos)
				continue;

			int nova_distancia = distancias[i_ponto] + minutos;

			// Relaxamento da aresta
			if (nova_distancia < distancias[i_vizinho])
			{
				distancias[i_vizinho] = nova_distancia;
				anteriores[i_vizinho] = i_ponto;

				atualizar_prioridade(heap, i_vizinho);
			}
		}
	}

	liberar_fila_prioridade(heap);
	free(visitados);

	return menor;
}

void busca_em_largura(cidade* cidade, int origem, int destino, int* distancias)
{
	int qntd_p = cidade->qntd_pontos;

	if (qntd_p == 0)
		return;

	int* fila = malloc(qntd_p * sizeof(int));
	verificar_memoria(fila != NULL);

	int inicio = 0;
	int fim = 0;
	
	for (int i = 0; i < qntd_p; i++)
	{
		distancias[i] = -1;

		if (i == origem || (origem == -1 && cidade->pontos[i]->UBS))
		{
			distancias[i] = 0;
			fila[fim++] = i;
		}
	}
    
	while (inicio < fim)
	{
		int i_ponto = fila[inicio++];
	
		if (i_ponto == destino)
			break;
	
		for (vizinhanca* atual = cidade->pontos[i_ponto]->vizinhos;	atual != NULL; atual = atual->proximo)
		{
			int i_vizinho = atual->vizinho->id;

			if (atual->trecho->liberado && distancias[i_vizinho] == -1)
			{
				distancias[i_vizinho] = distancias[i_ponto] + 1;
				fila[fim++] = i_vizinho;
			}
		}
	}

	free(fila);
}

void imprimir_rota(ponto** pontos, int* anteriores, int destino)
{
	if (anteriores[destino] != -1)
	{
		imprimir_rota(pontos, anteriores, anteriores[destino]);
		printf(" ");
	}
	printf("%s", pontos[destino]->codigo);
}

void consultar_caminho(cidade* cidade, char* ponto_a, char* ponto_b, bool contar_passos, bool mostrar_rota)
{
	int origem = procurar_indice(cidade, ponto_a);
	int destino = procurar_indice(cidade, ponto_b);

	if (origem == -1 || destino == -1)
	{
		printf("NAOEXISTE\n");
		return;
	}
	
	int qntd_p = cidade->qntd_pontos;

	if (contar_passos)
	{
		int* distancias = malloc(qntd_p * sizeof(int));
		verificar_memoria(distancias != NULL);

		busca_em_largura(cidade, origem, destino, distancias);
		
		if (distancias[destino] == -1)
			printf("SEMCAMINHO\n");
		else
			printf("%d\n", distancias[destino]);

		free(distancias);
		return;
	}

	int* distancias = malloc(qntd_p * sizeof(int));
	verificar_memoria(distancias != NULL);

	int* anteriores = malloc(qntd_p * sizeof(int));
	verificar_memoria(anteriores != NULL);

	dijkstra(cidade, anteriores, distancias, origem, destino, false);

	if (distancias[destino] == INT_MAX)
		printf("SEMCAMINHO\n");
	else
	{
		printf("%d", distancias[destino]);
	
		if (mostrar_rota)
		{
			printf(" ");
			imprimir_rota(cidade->pontos, anteriores, destino);
		}
		printf("\n");
	}

	free(distancias);
	free(anteriores);
}

void consultar_ubsprox(cidade* cidade, const char* ponto_a)
{
	int origem = procurar_indice(cidade, ponto_a);

	if (origem == -1)
	{
		printf("NAOEXISTE\n");
		return;
	}

	int qntd_p = cidade->qntd_pontos;
	
	int* distancias = malloc(qntd_p * sizeof(int));
	verificar_memoria(distancias != NULL);
	
	int* anteriores = malloc(qntd_p * sizeof(int));
	verificar_memoria(anteriores != NULL);
	
	int mais_proxima = dijkstra(cidade, anteriores, distancias, origem, -1, true);

	if (mais_proxima == -1)
		printf("NENHUMA\n");
	else
		printf("%s %d\n", cidade->pontos[mais_proxima]->codigo, distancias[mais_proxima]);
	
	free(distancias);
	free(anteriores);
}

void intercalar(
	char** codigos, 
	char** aux, 
	int inicio, 
	int meio, 
	int fim)
{
	int inicio_v1 = inicio;
	int inicio_v2 = meio + 1;
	int pos = inicio;

	while (inicio_v1 <= meio && inicio_v2 <= fim)
	{
		if (strcmp(codigos[inicio_v1], codigos[inicio_v2]) <= 0)
			aux[pos++] = codigos[inicio_v1++];
		else
			aux[pos++] = codigos[inicio_v2++];
	}

	while (inicio_v1 <= meio)
		aux[pos++] = codigos[inicio_v1++];

	while (inicio_v2 <= fim)
		aux[pos++] = codigos[inicio_v2++];

	for (int i = inicio; i <= fim; i++)
		codigos[i] = aux[i];
}

void merge_sort(char** codigos, char** aux, int inicio, int fim)
{	
	int meio;

	if (inicio < fim)
	{
		meio = inicio + (fim - inicio) / 2;
		merge_sort(codigos, aux, inicio, meio);
		merge_sort(codigos, aux, meio + 1, fim);
		intercalar(codigos, aux, inicio, meio, fim);
	}
}

void ordenar_codigos(char** codigos, int qntd_codigos)
{
	if (qntd_codigos <= 1)
		return;

	char** aux = malloc(qntd_codigos * sizeof(char*));
	verificar_memoria(aux != NULL);

	merge_sort(codigos, aux, 0, qntd_codigos - 1);

	free(aux);
}

void identificar_isolados(cidade* cidade)
{
	int qntd_p = cidade->qntd_pontos;

	if (qntd_p == 0)
	{
		printf("0\n");
		return;
	}
	
	int* distancias = malloc(qntd_p * sizeof(int));
	verificar_memoria(distancias != NULL);
	
	char** codigos = malloc(qntd_p * sizeof(char*));
	verificar_memoria(codigos != NULL);

	busca_em_largura(cidade, -1, -1, distancias);
	
	int qntd_codigos = 0;
	
	for (int i = 0; i < qntd_p; i++)
	{
		if (distancias[i] == -1)
		codigos[qntd_codigos++] = cidade->pontos[i]->codigo;
	}
	
	ordenar_codigos(codigos, qntd_codigos);

	printf("%d\n", qntd_codigos);
	
	for (int i = 0; i < qntd_codigos; i++)
		printf("%s\n", codigos[i]);
	
	free(distancias);
	free(codigos);
}