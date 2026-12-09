#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h> // O booleano fica mais legivel
#include <string.h>
#include <limits.h>

//Estrutura de dados para o grafo

//Vertices
typedef struct PONTO
{
	bool UBS;
	char* codigo;
	int grau; 
	int id;
}ponto;

typedef struct INDICE_PONTOS
{
	ponto** pontos;
	int tamanho;
	int capacidade;
} indice_pontos;

//Arestas
typedef struct TRECHO
{
	bool liberado;
	ponto* pontos[2]; //Ponteiro que aponta para pontos que conectam o trecho
	int minutos; // Peso em minutos do trecho
}trecho;

//Estruturas de dados para as listas de pontos e trechos
typedef struct NO_PONTO
{
	ponto* ponto;
	struct NO_PONTO* proximo_ponto;
}no_ponto;

typedef struct LISTA_PONTOS
{
	no_ponto* inicio;
	no_ponto* fim;
	indice_pontos* indice;
}lista_pontos;

typedef struct NO_TRECHO
{
	trecho* trecho;
	struct NO_TRECHO* proximo_trecho;
}no_trecho;

typedef struct LISTA_TRECHOS
{
	no_trecho* inicio;
	no_trecho* fim;
}lista_trechos;

//Grafo da cidade
typedef struct CIDADE
{
	unsigned qntd_pontos;
	lista_pontos* pontos; //Organizada em lista
	lista_trechos* trechos; //Organizada em lista
}cidade;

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

//Funções para manipulção e interação com as listas

//Para a lista de pontos. Função PONTO
void cadastrar_ponto(cidade* cidade, lista_pontos* lista_pontos, char* novo_codigo, bool se_eh_UBS)
{
	if (procurar_ponto(lista_pontos->indice, novo_codigo) != NULL)
  {
		printf("DUPLICADO\n");
		return;
  }

	no_ponto* novo_ponto = malloc(sizeof(no_ponto));
	verificar_memoria(novo_ponto != NULL);

	novo_ponto->ponto = malloc(sizeof(ponto));
	verificar_memoria(novo_ponto->ponto != NULL);

	novo_ponto->ponto->codigo = novo_codigo;
	novo_ponto->ponto->UBS = se_eh_UBS;
	novo_ponto->ponto->grau = 0;
	novo_ponto->ponto->id = cidade->qntd_pontos;

	novo_ponto->proximo_ponto = NULL;

	if (lista_pontos->inicio == NULL)
	{
		lista_pontos->inicio = novo_ponto;
		lista_pontos->fim = novo_ponto;
	}
	else
	{
		lista_pontos->fim->proximo_ponto = novo_ponto;
		lista_pontos->fim = novo_ponto;
	}


	inserir_indice(lista_pontos->indice, novo_ponto->ponto);

	cidade->qntd_pontos++;

	printf("OK\n");
}

//Para a lista de trechos. Função TRECHO.
void cadastrar_trecho(
	lista_trechos* trechos,
	lista_pontos* pontos,
	char* ponto_a,
	char* ponto_b,
	int minutos)
{
	ponto* pa = procurar_ponto(pontos->indice, ponto_a);

	ponto* pb = procurar_ponto(pontos->indice, ponto_b);

	if (pa == NULL || pb == NULL)
	{
		printf("NAOEXISTE\n");
		return;
	}

	if (minutos <= 0 || pa == pb)
	{
		printf("INVALIDO\n");
		return;
	}

	// Verificação de trechos duplicados
	for (no_trecho* atual = trechos->inicio;
		atual != NULL;
		atual = atual->proximo_trecho)
	{
		ponto* a = atual->trecho->pontos[0];
		ponto* b = atual->trecho->pontos[1];

		if ((a == pa && b == pb) || (a == pb && b == pa))
		{
			printf("DUPLICADO\n");
			return;
		}
	}

	no_trecho* novo_trecho = malloc(sizeof(no_trecho));
	verificar_memoria(novo_trecho != NULL);

	novo_trecho->trecho = malloc(sizeof(trecho));
	verificar_memoria(novo_trecho->trecho != NULL);

	novo_trecho->trecho->pontos[0] = pa;
	novo_trecho->trecho->pontos[1] = pb;

	novo_trecho->trecho->liberado = true;
	novo_trecho->trecho->minutos = minutos;

	novo_trecho->proximo_trecho = NULL;

	if (trechos->inicio == NULL)
	{
		trechos->inicio = novo_trecho;
		trechos->fim = novo_trecho;
	}
	else
	{
		trechos->fim->proximo_trecho = novo_trecho;
		trechos->fim = novo_trecho;
	}

	printf("OK\n");
}

//Função que altera o estado da aresta(trecho)
void alagar_ou_liberar(lista_trechos* trechos, char* ponto_a, char* ponto_b, bool libera)
{	
	for (no_trecho* no_aux = trechos->inicio; no_aux != NULL; no_aux = no_aux->proximo_trecho)
	{	
		char* codigo_a = no_aux->trecho->pontos[0]->codigo;
		char* codigo_b = no_aux->trecho->pontos[1]->codigo;

		if (!(strcmp(codigo_a, ponto_a) == 0 && strcmp(codigo_b, ponto_b) == 0) &&
			!(strcmp(codigo_a, ponto_b) == 0 && strcmp(codigo_b, ponto_a) == 0))
		{
			continue;
		}
	
		if (no_aux->trecho->liberado != libera)
		{
			no_aux->trecho->liberado = libera;
			printf("OK\n");
			return;
		}
	
		printf("JA\n");
		return;
	}

	printf("NAOEXISTE\n");
	return;
}

//Funções de manipulação e interação com o grafo
cidade* criar_cidade(void)
{
	cidade* grafo_cidade = malloc(sizeof(cidade));
	verificar_memoria(grafo_cidade != NULL);
	
	grafo_cidade->qntd_pontos = 0;
	
	grafo_cidade->pontos = malloc(sizeof(lista_pontos)); //Inicializados com 2 para uma margem
	verificar_memoria(grafo_cidade->pontos != NULL);

	grafo_cidade->trechos = malloc(sizeof(lista_trechos));
	verificar_memoria(grafo_cidade->trechos != NULL);

	grafo_cidade->pontos->inicio = NULL;
	grafo_cidade->pontos->fim = NULL;

	grafo_cidade->trechos->inicio = NULL;
	grafo_cidade->trechos->fim = NULL;
	grafo_cidade->pontos->indice = criar_indice();

	return grafo_cidade;
}

void liberar_cidade(cidade* cidade)
{
	no_trecho* trecho_atual = cidade->trechos->inicio;

	while (trecho_atual != NULL)
	{
		no_trecho* proximo = trecho_atual->proximo_trecho;

		free(trecho_atual->trecho);
		free(trecho_atual);

		trecho_atual = proximo;
	}

	no_ponto* ponto_atual = cidade->pontos->inicio;

	while (ponto_atual != NULL)
	{
		no_ponto* proximo = ponto_atual->proximo_ponto;

		free(ponto_atual->ponto->codigo);
		free(ponto_atual->ponto);
		free(ponto_atual);

		ponto_atual = proximo;
	}
	liberar_indice(cidade->pontos->indice);

	free(cidade->trechos);
	free(cidade->pontos);
	free(cidade);
}

//Funções auxiliares para implementação do algoritmo de dijkstra
void criar_vetor_pontos(cidade* cidade, ponto** vetor_pontos) 
 {
 	no_ponto* atual = cidade->pontos->inicio;
 	int i = 0;

 	while (atual != NULL) 
 	{
 		vetor_pontos[i++] = atual -> ponto;
 		atual = atual -> proximo_ponto;
 	}
 }

int procurar_indice(cidade* cidade, char* codigo) 
{
	ponto* encontrado = procurar_ponto(cidade->pontos->indice, codigo);

	if (encontrado == NULL)
		return -1;

	return encontrado->id;
}

//Algoritmo de dijkstra
int procurar_menor_distancia(int* distancias, bool* visitados, int qntd_pontos) 
{
	int menor = -1; // -1 pois nenhum ponto foi selecionado ainda

	for (int i = 0; i < qntd_pontos; i++)
	{
		if (distancias[i] != INT_MAX && !visitados[i])
		{
			if (menor == -1 || distancias[i] < distancias[menor])
			{
				menor = i;
			}
		}
	}
	
	return menor;
}

//Processamento do dijkstra
ponto* buscar_vizinho (trecho* trecho, ponto* ponto) 
{
	if (!trecho->liberado)
		return NULL;

	if (trecho->pontos[0] == ponto) 
		return trecho->pontos[1];
	else if (trecho->pontos[1] == ponto)
		return trecho->pontos[0];

	return NULL;
}

void dijkstra(
	cidade* cidade, 
	ponto** vetor_pontos, 
	int* anteriores, 
	int* distancias, 
	int origem, 
	int destino, 
	bool contar_passos) 
{
	int qntd_pontos = cidade->qntd_pontos;

	// Alocando memoria para vetor visitados e inicializando elementos com false
	bool* visitados = calloc(qntd_pontos, sizeof(bool));
	verificar_memoria(visitados != NULL);

	// Inicialização dos vetores
	for (int i = 0; i < qntd_pontos; i++) 
	{
		anteriores[i] = -1; // -1 pois ponto ainda é desconhecido
		distancias[i] = INT_MAX; // INT_MAX pois caminho até o ponto ainda é desconhecido
	}

	distancias[origem] = 0;

	for (int i = 0; i < qntd_pontos; i++) 
	{
		int i_ponto = procurar_menor_distancia(distancias, visitados, qntd_pontos);

		if (i_ponto == -1)
			break;

		visitados[i_ponto] = true;

		if (i_ponto == destino) 
			break;

		for (no_trecho* trecho_atual = cidade->trechos->inicio; 
			trecho_atual != NULL; 
			trecho_atual = trecho_atual->proximo_trecho) 
		{
			trecho* trecho = trecho_atual->trecho;

			ponto* vizinho = buscar_vizinho(trecho, vetor_pontos[i_ponto]);

			if (vizinho == NULL) 
				continue;

			int i_vizinho = vizinho->id;

			int peso_trecho;
		
			if (contar_passos) 
				peso_trecho = 1;
			else 
				peso_trecho = trecho->minutos;

			if (i_vizinho != -1 &&
				!visitados[i_vizinho] &&
				distancias[i_ponto] <= INT_MAX - peso_trecho &&
				distancias[i_ponto] + peso_trecho < distancias[i_vizinho]) 
			{
				distancias[i_vizinho] = distancias[i_ponto] + peso_trecho;
				anteriores[i_vizinho] = i_ponto;
			}
		}
	}

	free(visitados);
}

// Implementando PASSOS, TEMPO E ROTA

void imprimir_rota(ponto** vetor_pontos, int* anterior, int destino) 
{
	if (anterior[destino] != -1) 
	{
		imprimir_rota(vetor_pontos, anterior, anterior[destino]);
		printf(" ");
	}

	printf("%s", vetor_pontos[destino] -> codigo);
}

void liberar_auxiliares(ponto** vetor_pontos, int* distancias, int* anteriores)
{
	free(vetor_pontos);
	free(distancias);
	free(anteriores);
}

//Gerencia dijkstra e funções PASSOS, TEMPO E ROTA
void consultar_caminho(
	cidade* cidade,
	char* ponto_a,
	char* ponto_b,
	bool contar_passos, // True para mostrar o número de trechos de a ate b
	bool mostrar_rota) // True para mostrar pontos do caminho de a ate b
{
	int qntd_pontos = cidade->qntd_pontos;

	if (qntd_pontos == 0) 
	{
		printf("NAOEXISTE\n");
		return;
	}

	ponto** vetor_pontos = malloc(qntd_pontos * sizeof(ponto*));
	verificar_memoria(vetor_pontos != NULL);

	int* distancia = malloc(qntd_pontos * sizeof(int));
	verificar_memoria(distancia != NULL);

	int* anterior = malloc(qntd_pontos * sizeof(int));
	verificar_memoria(anterior != NULL);

	criar_vetor_pontos(cidade, vetor_pontos);

	int origem = procurar_indice(cidade, ponto_a);

	int destino = procurar_indice(cidade, ponto_b);

	if (origem == -1 || destino == -1)
		printf("NAOEXISTE\n");
	else 
	{
		dijkstra(cidade, vetor_pontos, anterior, distancia, origem, destino, contar_passos);

		if (distancia[destino] == INT_MAX)
			printf("SEMCAMINHO\n");
		else 
		{
			printf("%d", distancia[destino]);

			if (mostrar_rota) 
			{
				printf(" ");

				imprimir_rota(vetor_pontos, anterior, destino);
			}

			printf("\n");
		}
	}

	liberar_auxiliares(vetor_pontos, distancia, anterior);
}

void consultar_ubsprox(cidade* cidade, char* ponto_a)
{
	int qntd_pontos = cidade->qntd_pontos;

	if (qntd_pontos == 0) 
	{
		printf("NAOEXISTE\n");

		return;
	}

 	ponto** vetor_pontos = malloc(qntd_pontos * sizeof(ponto*));
	verificar_memoria(vetor_pontos != NULL);

	int* distancias = malloc(qntd_pontos * sizeof(int));
	verificar_memoria(distancias != NULL);

	int* anteriores = malloc(qntd_pontos * sizeof(int));
	verificar_memoria(anteriores != NULL);

	criar_vetor_pontos(cidade, vetor_pontos);

	int origem = procurar_indice(cidade, ponto_a);

	if (origem == -1) 
	{
		printf("NAOEXISTE\n");	

		liberar_auxiliares(vetor_pontos, distancias, anteriores);

		return;
	}

	if (vetor_pontos[origem]->UBS) 
	{
		printf("%s 0\n", ponto_a);

		liberar_auxiliares(vetor_pontos, distancias, anteriores);

		return;
	}

	dijkstra(cidade, vetor_pontos, anteriores, distancias, origem, -1, false);
	
	int mais_proxima = -1;

	for (int i = 0; i < qntd_pontos; i++) 
	{
		if (!vetor_pontos[i]->UBS || distancias[i] == INT_MAX) 
			continue;

		if (mais_proxima == -1 || distancias[i] < distancias[mais_proxima])
			mais_proxima = i;
	}

	if (mais_proxima == -1) 
		printf("NENHUMA\n");
	else
		printf("%s %d\n", vetor_pontos[mais_proxima] -> codigo, distancias[mais_proxima]);

	liberar_auxiliares(vetor_pontos, distancias, anteriores);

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
	int qntd_pontos = cidade->qntd_pontos;

	if (qntd_pontos == 0) 
	{
		printf("0\n");
		return;
	}

	ponto** pontos = malloc(qntd_pontos * sizeof(ponto*));
	verificar_memoria(pontos != NULL);

	bool* visitados = calloc(qntd_pontos, sizeof(bool));
	verificar_memoria(visitados != NULL);

	int* fila = malloc(qntd_pontos * sizeof(int));
	verificar_memoria(fila != NULL);

	char** codigos = malloc(qntd_pontos * sizeof(char*));
	verificar_memoria(codigos != NULL);

	criar_vetor_pontos(cidade, pontos);

	//Indices de controle da fila
	int inicio = 0;
	int fim = 0;

	for (int i = 0; i < qntd_pontos; i++)
	{	
		if (pontos[i]->UBS)
		{
			visitados[i] = true;
			fila[fim++] = i;
		}
	}

	while (inicio < fim) 
	{
		int i_ponto = fila[inicio++];

		for (no_trecho* trecho_atual = cidade->trechos->inicio; 
			trecho_atual != NULL; 
			trecho_atual = trecho_atual->proximo_trecho)
		{
			trecho* trecho = trecho_atual->trecho;

			ponto* vizinho = buscar_vizinho(trecho, pontos[i_ponto]);

			if (vizinho == NULL)
				continue;
		
			int	i_vizinho = vizinho->id;

			if (i_vizinho != -1 && 
				!visitados[i_vizinho] &&
				fim < qntd_pontos)
			{
				visitados[i_vizinho] = true;
				fila[fim++] = i_vizinho;
			}
		}
	}

	int qntd_codigos = 0;

	for (int i = 0; i < qntd_pontos; i++)
	{
		if (!visitados[i]) 
			codigos[qntd_codigos++] = pontos[i]->codigo;
	}

	ordenar_codigos(codigos, qntd_codigos);

	printf("%d\n", qntd_codigos);

	for(int i = 0; i < qntd_codigos; i++) 
		printf("%s\n", codigos[i]);

	free(pontos);
	free(visitados);
	free(fila);
	free(codigos);
}

//void criticos(){}
