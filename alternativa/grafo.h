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
}ponto;

//Arestas
typedef struct TRECHO
{
	bool liberado;
	ponto** pontos; //Ponteiro que aponta para pontos que conectam o trecho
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

//Funções para manipulção e interação com as listas

//Para a lista de pontos. Função PONTO
void cadastrar_ponto(
	cidade* cidade,
	lista_pontos* lista_pontos, 
	char* novo_codigo, 
	bool se_eh_UBS)
{
	//Verificação se já existe o vértice(ponto).
	no_ponto* no_aux = lista_pontos -> inicio;

	while (no_aux != NULL)
	{
		if (strcmp(no_aux -> ponto -> codigo, novo_codigo) == 0)
		{
			printf("DUPLICADO\n");
			return;
		}	
	
		no_aux = no_aux -> proximo_ponto;
	}
	
	//Inicialização e alocação de um novo vértice (ponto).
	no_ponto* novo_ponto = malloc(sizeof(no_ponto));

	if (novo_ponto == NULL) 
	{
		printf("Erro ao alocar no_ponto.\n");
		exit(EXIT_FAILURE);
	}

	novo_ponto -> ponto = malloc(sizeof(ponto));

	if (novo_ponto -> ponto == NULL) 
	{
		printf("Erro ao alocar ponto.\n");
		free(novo_ponto);
		exit(EXIT_FAILURE);
	}
	
	novo_ponto -> ponto -> codigo = novo_codigo; 
	novo_ponto -> ponto -> UBS = se_eh_UBS;
	novo_ponto -> ponto -> grau = 0;

	novo_ponto -> proximo_ponto = NULL;

	if (lista_pontos -> inicio == NULL)
	{
		lista_pontos -> inicio = novo_ponto;
		lista_pontos -> fim = novo_ponto;
	} 
	else
	{
		lista_pontos -> fim -> proximo_ponto = novo_ponto;	
		lista_pontos -> fim = novo_ponto;
	}

	cidade -> qntd_pontos += 1;
	printf("OK\n");

	return;
}

//Para a lista de trechos. Função TRECHO.
void cadastrar_trecho( 
	lista_trechos* trechos, 
	lista_pontos* pontos,
	char* ponto_a, 
	char* ponto_b, 
	int minutos)
{
	//Criação de um vetor char para os pontos
	char **vetor_pontos = malloc(2*sizeof(char**)); 
	vetor_pontos[0] = ponto_a;
	vetor_pontos[1] = ponto_b;
	
	//Verificação se o tempo não é 0 ou negativo e se não há tentativa de criação de um laço.
	if (minutos <= 0 || strcmp(ponto_a, ponto_b) == 0)
	{
		printf("INVALIDO\n");
		return;
	}
	
	//Validação se os vértices (pontos) já foram cadastrados.
	ponto** guard_aux = malloc(2*sizeof(ponto*));// Aproveitar o loop para a alocação dos vértices na aresta mais tarde.
	
	for(int i = 0; i < 2; ++i)
	{ 
		no_ponto* no_aux = pontos -> inicio;

		while (true)
		{
			if (no_aux == NULL)
			{
				free(guard_aux);
				printf("NAOEXISTE\n");
				return;	
			}
			
			if (strcmp(no_aux -> ponto -> codigo,*(vetor_pontos + i)) == 0)
			{
				*(guard_aux + i) = no_aux -> ponto;
				break;
			}
			
			no_aux = no_aux -> proximo_ponto;
		}
	}

	//verificação se não há tentativa de criação de arestas paralelas
	no_trecho* no_aux = trechos -> inicio;

	while (no_aux != NULL)
	{
		if ((strcmp(no_aux -> trecho -> pontos[0] -> codigo, ponto_a) == 0 && 
			strcmp(no_aux -> trecho -> pontos[1] -> codigo, ponto_b) == 0) 
			|| 
			(strcmp(no_aux -> trecho -> pontos[0] -> codigo, ponto_b) == 0 && 
			strcmp(no_aux -> trecho -> pontos[1] -> codigo, ponto_a) == 0))
		{
			printf("DUPLICADO\n");
			return;
		}	
		
		no_aux = no_aux -> proximo_trecho;
	}

	free(no_aux);

	//Inicialização do nó da aresta 
	no_trecho* novo_trecho = malloc(sizeof(no_trecho));
	novo_trecho -> trecho = malloc(sizeof(trecho));
	
	novo_trecho -> trecho -> pontos = malloc(2*sizeof(ponto*));
	novo_trecho -> trecho -> pontos[0] = *(guard_aux + 0);
	novo_trecho -> trecho -> pontos[1] = *(guard_aux + 1);
	
	free(guard_aux);

	novo_trecho -> trecho -> liberado = true;
	novo_trecho -> trecho -> minutos = minutos;
	novo_trecho->proximo_trecho = NULL;

	if (trechos -> inicio == NULL)
	{
		trechos -> inicio = novo_trecho;
		trechos -> fim = novo_trecho;
	}

	else
	{
		trechos -> fim -> proximo_trecho = novo_trecho;	
		trechos -> fim = novo_trecho;
	}

	printf("OK\n");

	return;
}

//Função que altera o estado da aresta(trecho)
void alaga_ou_libera(
	lista_trechos* trechos, 
	char* ponto_a, 
	char* ponto_b, 
	bool libera)
{	
	for (no_trecho* no_aux = trechos -> inicio; no_aux != NULL; no_aux = no_aux -> proximo_trecho)
	{	
		char* codigo_a = no_aux -> trecho -> pontos[0] ->codigo;
		char* codigo_b = no_aux -> trecho -> pontos[1] -> codigo;

		if (!(strcmp(codigo_a, ponto_a) == 0 && strcmp(codigo_b, ponto_b) == 0) &&
			!(strcmp(codigo_a, ponto_b) == 0 && strcmp(codigo_b, ponto_a) == 0))
		{
			continue;
		}
	
		if (no_aux -> trecho -> liberado != libera)
		{
			no_aux -> trecho -> liberado = libera;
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
	
	grafo_cidade -> qntd_pontos = 0;
	grafo_cidade -> pontos = malloc(sizeof(lista_pontos)); //Inicializados com 2 para uma margem
	grafo_cidade -> trechos = malloc(sizeof(lista_trechos));

	grafo_cidade -> pontos -> inicio = NULL;
	grafo_cidade -> pontos -> fim = NULL;

	grafo_cidade -> trechos -> inicio = NULL;
	grafo_cidade -> trechos -> fim = NULL;

	return grafo_cidade;
}

void liberar_cidade(cidade* cidade)
{
	free(cidade -> trechos);
	free(cidade -> pontos);
	free(cidade);

	return;
}

//Funções auxiliares para implementação do algoritmo de dijkstra
void criar_vetor_pontos(cidade* cidade, ponto** vetor_pontos) 
 {
 	no_ponto* atual = cidade -> pontos ->inicio;
 	int i = 0;

 	while (atual != NULL) 
 	{
 		vetor_pontos[i++] = atual -> ponto;
 		atual = atual -> proximo_ponto;
 	}
 }

int procurar_indice(ponto** vetor_pontos, int qntd_vertices, const char* codigo) 
{
	for (int i = 0; i < qntd_vertices; i++) 
	{
		if (strcmp(vetor_pontos[i] -> codigo, codigo) == 0) 
		{
			return i;
		}
	}

	return -1;
}

int procurar_indice_ponteiro(ponto** vetor_pontos, int qntd_vertices, ponto* ponto) 
{
	for (int i = 0; i < qntd_vertices; i++) 
	{
		if (vetor_pontos[i] == ponto) 
		{
			return i;
		}
	}

	return -1;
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
void menor_caminho(
	cidade* cidade,
	ponto** vetor_pontos,
	int* anteriores,
	int* distancias,
	int origem,
	int destino,
	bool contar_passos) 
{
	int qntd_pontos = cidade -> qntd_pontos;

	// Alocando memoria para vetor visitados e inicializando elementos com false
	bool* visitados = calloc(qntd_pontos, sizeof(bool));

	if (visitados == NULL)
	{
		printf("Erro ao alocar vetor de visitados.\n");
		exit(EXIT_FAILURE);
	}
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

		no_trecho* trecho_atual = cidade -> trechos -> inicio;

		while (trecho_atual != NULL) 
		{
			trecho* trecho = trecho_atual -> trecho;

			if (!trecho -> liberado) 
			{
				trecho_atual = trecho_atual->proximo_trecho;
				continue;
			}

			ponto* vizinho = NULL;

			if (trecho -> pontos[0] == vetor_pontos[i_ponto]) 
				vizinho = trecho -> pontos[1];

			else if (trecho -> pontos[1] == vetor_pontos[i_ponto])
				vizinho = trecho -> pontos[0];

			if (vizinho != NULL) 
			{
				int i_vizinho = procurar_indice_ponteiro(vetor_pontos, qntd_pontos, vizinho);

				int peso_trecho;
		
				if (contar_passos) 
    			peso_trecho = 1;

				else 
					peso_trecho = trecho -> minutos;

				if (i_vizinho != -1 &&
					!visitados[i_vizinho] &&
					distancias[i_ponto] <= INT_MAX - peso_trecho &&
					distancias[i_ponto] + peso_trecho < distancias[i_vizinho]) 
				{
					distancias[i_vizinho] = distancias[i_ponto] + peso_trecho;
					anteriores[i_vizinho] = i_ponto;
				}
			}

			trecho_atual = trecho_atual -> proximo_trecho;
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
	int qntd_pontos = cidade -> qntd_pontos;

	if (qntd_pontos == 0) 
	{
		printf("NAOEXISTE\n");
		return;
	}

	ponto** vetor_pontos = malloc(qntd_pontos * sizeof(ponto*));

	int* distancia = malloc(qntd_pontos * sizeof(int));
	int* anterior = malloc(qntd_pontos * sizeof(int));

	if (vetor_pontos == NULL ||
		distancia == NULL ||
		anterior == NULL) 
	{
		printf("Erro ao alocar vetores auxiliares.\n");
		liberar_auxiliares(vetor_pontos, distancia, anterior);

		exit(EXIT_FAILURE);
	}

	criar_vetor_pontos(cidade, vetor_pontos);

	int origem = procurar_indice(vetor_pontos, qntd_pontos, ponto_a);

	int destino = procurar_indice(vetor_pontos, qntd_pontos, ponto_b);

	if (origem == -1 || destino == -1)
		printf("NAOEXISTE\n");

	else 
	{
		menor_caminho(cidade, vetor_pontos, anterior, distancia, origem, destino, contar_passos);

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

void ubsprox(cidade* cidade, char* ponto_a)
{
	int qntd_pontos = cidade -> qntd_pontos;

	if (qntd_pontos == 0) 
	{
		printf("NAOEXISTE\n");

		return;
	}

 	ponto** vetor_pontos = malloc(qntd_pontos * sizeof(ponto*));

	int* distancias = malloc(qntd_pontos * sizeof(int));
	int* anteriores = malloc(qntd_pontos * sizeof(int));

	if (vetor_pontos == NULL ||
		distancias == NULL ||
		anteriores == NULL) 
	{
		printf("Erro ao alocar vetores auxiliares.\n");
		liberar_auxiliares(vetor_pontos, distancias, anteriores);

		exit(EXIT_FAILURE);
	}

	criar_vetor_pontos(cidade, vetor_pontos);

	int origem = procurar_indice(vetor_pontos, qntd_pontos, ponto_a);

	if (origem == -1) 
	{
		printf("NAOEXISTE\n");	

		liberar_auxiliares(vetor_pontos, distancias, anteriores);

		return;
	}

	if (vetor_pontos[origem] -> UBS) 
	{
		printf("%s 0\n", ponto_a);

		liberar_auxiliares(vetor_pontos, distancias, anteriores);

		return;
	}

	menor_caminho(cidade, vetor_pontos, anteriores, distancias, origem, -1, false);
	
	int mais_proxima = -1;

	for (int i = 0; i < qntd_pontos; i++) 
	{
		if (!vetor_pontos[i] -> UBS || distancias[i] == INT_MAX) 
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

void isolados(cidade* cidade) 
{
	int qntd_pontos = cidade->qntd_pontos;

	if (qntd_pontos == 0) 
	{
		printf("0\n");
		return;
	}

	ponto** pontos = malloc(qntd_pontos * sizeof(ponto*));
	bool* visitados = calloc(qntd_pontos, sizeof(bool));
	int* fila = malloc(qntd_pontos * sizeof(int));
	char** codigos = malloc(qntd_pontos * sizeof(char*));

	if (pontos == NULL ||
		visitados == NULL ||
		fila == NULL ||
		codigos == NULL) 
	{	
		printf("Erro ao alocar vetores auxiliares.\n");
		free(pontos);
		free(visitados);
		free(fila);
		free(codigos);

		exit(EXIT_FAILURE);
	}

	criar_vetor_pontos(cidade, pontos);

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

			if (!trecho -> liberado) 
				continue;

			ponto* vizinho = NULL;

			if (trecho->pontos[0] == pontos[i_ponto]) 
				vizinho = trecho -> pontos[1];

			else if (trecho -> pontos[1] == pontos[i_ponto])
				vizinho = trecho -> pontos[0];

			if (vizinho == NULL)
				continue;
		
			int	i_vizinho = procurar_indice_ponteiro(pontos, qntd_pontos, vizinho);

			if (!visitados[i_vizinho])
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
		{
			codigos[qntd_codigos++] = pontos[i]->codigo;
		}
	}

	// Ordenar os códigos armazenados.

	printf("%d", qntd_codigos);

	for(int i = 0; i < qntd_codigos; i++) 
	{
		printf("%s\n", codigos[i]);
	}

	free(pontos);
	free(visitados);
	free(fila);
	free(codigos);
}

//void criticos(){}