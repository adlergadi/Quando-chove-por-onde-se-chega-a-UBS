#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h> // O booleano fica mais legivel
#include <string.h>
#include <limits.h>

/*Estrutura de dados para o grafo*/
typedef struct VERTICE
{
	bool UBS;
	char* codigo;
	int grau;
}vertice;

typedef struct ARESTA
{
	bool liberado;
	vertice** pontos; //Ponteiro que aponta para pontos usados na aresta
	int minutos; // Peso da aresta
}aresta;

/*Estrutura de dados para a lista*/
typedef struct NO_VERTICE
{
	vertice* vertice;
	struct NO_VERTICE* proximo_vertice;
}no_vertice;

typedef struct LISTA_VERTICE
{
	no_vertice* inicio;
	no_vertice* fim;
}lista_vertice;

typedef struct NO_ARESTA
{
	aresta* aresta;
	struct NO_ARESTA* proxima_aresta;
}no_aresta;

typedef struct LISTA_ARESTA
{
	no_aresta* inicio;
	no_aresta* fim;
}lista_aresta;

/*Grafo*/
typedef struct GRAFO
{
	unsigned nro_vertices;
	lista_vertice* vertices; //Organizada em lista
	lista_aresta* arestas; //Organizada em lista
}grafo;

/*Funções para manipulção e interação com as listas*/

//Para a lista de vértices. É a função PONTO
void cadastrar_ponto(grafo* grafo_da_cidade ,lista_vertice* lista, char* novo_codigo, bool se_eh_UBS)
{
	//Verificação se já existe o vértice(ponto).
	no_vertice* no_aux = lista -> inicio;

	while (no_aux != NULL)
	{
		if ( strcmp(no_aux -> vertice -> codigo, novo_codigo) == 0)
		{
			printf("DUPLICADO\n");
			return;
		}	
	
		no_aux = no_aux -> proximo_vertice;
	}
	
	//Inicialização e alocação de um novo vértice (ponto).
	no_vertice* novo_vertice = malloc(sizeof(no_vertice));
	novo_vertice -> vertice = malloc(sizeof(vertice));
	
	novo_vertice -> vertice -> codigo = novo_codigo; 
	novo_vertice -> vertice -> UBS = se_eh_UBS;
	novo_vertice -> vertice -> grau = 0;

	novo_vertice -> proximo_vertice = NULL;

	if (lista -> inicio == NULL)
	{
		lista -> inicio = novo_vertice;
		lista -> fim = novo_vertice;
	}

	else{
	
		lista -> fim -> proximo_vertice = novo_vertice;	
		lista -> fim = novo_vertice;

	}

	grafo_da_cidade -> nro_vertices += 1;
	printf("OK\n");

	return;
}

//Para a lista de arestas.É a função TRECHO.
void cadastrar_trecho( lista_aresta* lista_a, lista_vertice* lista_v,char* ponto_a, char* ponto_b, int peso)
{
	//Criação de um vetor char para os pontos
	char **pontos = malloc(2*sizeof(char**)); 
	pontos[0] = ponto_a;
	pontos[1] = ponto_b;
	
	//Verificação se o tempo não é 0 ou negativo e se não há tentativa de criação de um laço.
	if (peso <= 0 || strcmp(ponto_a,ponto_b) == 0)
	{
		printf("INVALIDO\n");
		return;
	}
	
	//Validação se os vértices (pontos) já foram cadastrados.
	vertice** guard_aux = malloc(2*sizeof(vertice*));// Aproveitar o loop para a alocação dos vértices na aresta mais tarde.
	
	for(int index_p = 0; index_p < 2; ++index_p)
	{ 
		no_vertice* no_aux = lista_v -> inicio;

		while (true)
		{
			if (no_aux == NULL)
			{
				free(guard_aux);
				printf("NÃO EXISTE\n");
				return;	
			}
			
			if ( strcmp(no_aux -> vertice -> codigo,*(pontos + index_p)) == 0)
			{
				*(guard_aux + index_p) = no_aux -> vertice;
				break;
			}
			
			no_aux = no_aux -> proximo_vertice;
		}
	}

	//verificação se não há tentativa de criação de arestas paralelas
	no_aresta* no_aux = lista_a -> inicio;

	while (no_aux != NULL)
	{
		if ((strcmp(no_aux -> aresta -> pontos[0] -> codigo,ponto_a) == 0 && 
		strcmp(no_aux -> aresta -> pontos[1] -> codigo,ponto_b) == 0) 
		|| 
		(strcmp(no_aux -> aresta -> pontos[0] -> codigo,ponto_b) && 
		strcmp(no_aux -> aresta -> pontos[1] -> codigo,ponto_a) == 0))
		{
			printf("DUPLICADO\n");
			return;
		}	
		
		no_aux = no_aux->proxima_aresta;
	}

	free(no_aux);

	//Inicialização do nó da aresta 
	no_aresta* nova_aresta = malloc(sizeof(no_aresta));
	nova_aresta -> aresta = malloc(sizeof(aresta));
	
	nova_aresta -> aresta -> pontos = malloc(2*sizeof(vertice*));
	nova_aresta -> aresta -> pontos[0] = *(guard_aux + 0);
	nova_aresta -> aresta -> pontos[1] = *(guard_aux + 1);
	
	free(guard_aux);

	nova_aresta -> aresta -> liberado = true;
	nova_aresta -> aresta -> minutos = peso;
	nova_aresta->proxima_aresta = NULL;

	if (lista_a -> inicio == NULL)
	{
		lista_a -> inicio = nova_aresta;
		lista_a -> fim = nova_aresta;
	}

	else
	{
		lista_a -> fim -> proxima_aresta = nova_aresta;	
		lista_a -> fim = nova_aresta;
	}

	printf("OK\n");

	return;
}

//Função que altera o estado da aresta(trecho)
void alaga_ou_libera(lista_aresta* arestas, lista_vertice* vertices, char* ponto_a, char* ponto_b, bool libera)
{
	no_aresta* no_aux = arestas -> inicio;
	
	while(no_aux != NULL)
	{
		if( (strcmp(no_aux -> aresta -> pontos[0] -> codigo,ponto_a) == 0 && 
		strcmp(no_aux -> aresta -> pontos[1] -> codigo,ponto_b) == 0) || 
		(strcmp(no_aux -> aresta -> pontos[0] -> codigo,ponto_b) == 0 
		&& strcmp(no_aux -> aresta -> pontos[1] -> codigo,ponto_a)) == 0)
		{
			if (no_aux -> aresta -> liberado != libera)
			{
				no_aux -> aresta -> liberado = libera;
				printf("OK\n");
				return;
			}
			
			else
			{
				printf("JA\n");
				return;
			}
		
		}	
	
		no_aux = no_aux -> proxima_aresta;
	
	}

	printf("NÃO EXISTE\n");
	return;
}

//Funções de manipulação e interação com o grafo
grafo* criar_grafo(void)
{
	grafo* grafo_da_cidade = malloc(sizeof(grafo));
	
	grafo_da_cidade -> nro_vertices = 0;
	grafo_da_cidade -> vertices = malloc(sizeof(vertice)); //Inicializados com 2 para uma margem
	grafo_da_cidade -> arestas = malloc(sizeof(vertice));

	grafo_da_cidade->vertices->inicio = NULL;
	grafo_da_cidade->vertices->fim = NULL;

	grafo_da_cidade->arestas->inicio = NULL;
	grafo_da_cidade->arestas->fim = NULL;

	return grafo_da_cidade;
}

void libera_grafo(grafo* grafo_da_cidade)
{
	free(grafo_da_cidade -> arestas);
	free(grafo_da_cidade -> vertices);
	free(grafo_da_cidade);

	return;
}

//Funções auxiliares para implementação do algoritmo de dijkstra

void criar_vetor_vertices(grafo* grafo_da_cidade, vertice** vetor_vertices) 
 {
 	no_vertice* atual = grafo_da_cidade->vertices->inicio;
 	int indice = 0;

 	while (atual != NULL) 
 	{
 		vetor_vertices[indice] = atual->vertice;
 		indice++;
 		atual = atual->proximo_vertice;
 	}
 }

int procurar_indice(vertice** vetor_vertices, int nro_vertices, const char* codigo) 
{
	for (int i = 0; i < nro_vertices; i++) 
	{
		if (strcmp(vetor_vertices[i]->codigo, codigo) == 0) 
		{
			return i;
		}
	}

	return -1;
}

int procurar_indice_ponteiro(vertice** vetor_vertices, int nro_vertices, vertice* ponto) 
{
	for (int i = 0; i < nro_vertices; i++) 
	{
		if (vetor_vertices[i] == ponto) 
		{
			return i;
		}
	}

	return -1;
}


//Algoritmo de dijkstra e pilha de visitados.

typedef struct NO_VISITADO
{
	vertice* vetor_v;
	struct NO_VISITADO* proximo_visitado;

}no_visitado;

int procura_menor_distancia( int* distancia, bool* visitado, int nro_vertices) 
{
	int menor = -1;

	for (int i = 0; i < nro_vertices; i++)
	{
		if (distancia[i] != INT_MAX && !visitado[i])
		{
			if (menor == -1 || distancia[i] < distancia[menor])
			{
				menor = i;
			}
		}
	}
	
	return menor;
}

void menor_caminho(
	grafo* grafo_da_cidade,
	vertice** vetor_vertices,
	int* anterior,
	int* distancia,
	int origem,
	int destino,
	bool contar_passos) 
{
	int nro_vertices = grafo_da_cidade->nro_vertices;

	bool* visitado = calloc(nro_vertices, sizeof(bool));

	if (visitado == NULL)
		exit(EXIT_FAILURE);

	// Inicialização dos vetores
	for (int i = 0; i < nro_vertices; i++) 
	{
		anterior[i] = -1;
		distancia[i] = INT_MAX;
	}

	distancia[origem] = 0;

	for (int i = 0; i < nro_vertices; i++) 
	{
		int j = procura_menor_distancia(distancia, visitado, nro_vertices);

		if (j == -1)
			break;

		visitado[j] = true;

		if (j == destino) 
			break;

		no_aresta* atual = grafo_da_cidade->arestas->inicio;

		while (atual != NULL) 
		{
			aresta* trecho = atual->aresta;

			if (!trecho->liberado) 
			{
				atual = atual->proxima_aresta;
				continue;
			}

			vertice* vizinho = NULL;

			if (trecho->pontos[0] == vetor_vertices[j]) 
				vizinho = trecho->pontos[1];

			else if (trecho->pontos[1] == vetor_vertices[j])
					vizinho = trecho->pontos[0];

			if (vizinho != NULL) 
			{
				int v = procurar_indice_ponteiro(vetor_vertices, nro_vertices,vizinho);

				int peso;
				if (contar_passos) 
    			peso = 1;
				else 
					peso = trecho->minutos;

				if (v != -1 &&
						!visitado[v] &&
						distancia[j] <= INT_MAX - peso &&
						distancia[j] + peso < distancia[v]) {

						distancia[v] = distancia[j] + peso;
						anterior[v] = j;
				}
			}

			atual = atual->proxima_aresta;
		}
	}

	free(visitado);
}

// Implementando PASSOS, TEMPO E ROTA

//Funçoẽs auxiliares
void imprimir_rota(vertice** vetor_vertices, int* anterior, int destino) 
{
	if (anterior[destino] != -1) 
	{
		imprimir_rota(vetor_vertices, anterior, anterior[destino]);
		printf(" ");
	}

	printf("%s", vetor_vertices[destino]->codigo);
}

void consultar_caminho(
	grafo* grafo_da_cidade,
	char* ponto_a,
	char* ponto_b,
	bool contar_passos,
	bool mostrar_rota) 
{
	int n = grafo_da_cidade->nro_vertices;

	if (n == 0) 
	{
		printf("NÃO EXISTE\n");
		return;
	}

	vertice** vetor_vertices = malloc(n * sizeof(vertice*));

	int* distancia = malloc(n * sizeof(int));
	int* anterior = malloc(n * sizeof(int));

	if (vetor_vertices == NULL ||
		distancia == NULL ||
		anterior == NULL) 
	{
		free(vetor_vertices);
		free(distancia);
		free(anterior);

		exit(EXIT_FAILURE);
	}

	criar_vetor_vertices(grafo_da_cidade, vetor_vertices);

	int origem = procurar_indice(vetor_vertices, n, ponto_a);

	int destino = procurar_indice(vetor_vertices, n, ponto_b);

	if (origem == -1 || destino == -1)
		printf("NÃO EXISTE\n");
	else 
	{
		menor_caminho(grafo_da_cidade, vetor_vertices, anterior, distancia, origem, destino, contar_passos);

		if (distancia[destino] == INT_MAX)
			printf("SEM CAMINHO\n");
		else 
		{
			printf("%d", distancia[destino]);

			if (mostrar_rota) 
			{
				printf(" ");

				imprimir_rota(vetor_vertices, anterior, destino);
			}

			printf("\n");
		}
	}

	free(vetor_vertices);
	free(distancia);
	free(anterior);
}

void passos(grafo* grafo_da_cidade, char* ponto_a, char* ponto_b) 
{
	consultar_caminho(grafo_da_cidade, ponto_a, ponto_b, true, false);
}

void tempo(grafo* grafo_da_cidade, char* ponto_a, char* ponto_b) 
{
  consultar_caminho(grafo_da_cidade, ponto_a, ponto_b, false, false);
}

void rota(grafo* grafo_da_cidade, char* ponto_a, char* ponto_b) 
{
	consultar_caminho(grafo_da_cidade, ponto_a, ponto_b, false, true);
}

//void ubsprox() {}

void isolados(grafo* grafo_cidade, lista_vertice* vertices) 
{
	int qntd = 0;
	char codigos[grafo_cidade->nro_vertices];
	int i = 0;
	
	no_vertice* aux = vertices->inicio;

	while(aux != NULL)
	{
		if (aux->vertice->grau == 0)
		{
			qntd++;

			codigos[i++] = *(aux->vertice->codigo);
		}

		aux->proximo_vertice;

	}

	printf("Quantidade de isolados: %d\n", qntd);

	for(int i = 0; i < qntd; i++) {
		printf("%c", codigos[i]);
	}
}




