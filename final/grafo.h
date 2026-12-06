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
} cidade;

void verificar_memoria(bool alocado)
{
  if (!alocado)
  {
    printf("Erro ao alocar memoria.\n");
    exit(EXIT_FAILURE);
  }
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

  return grafo;
}

int procurar_indice(cidade* cidade, char* codigo)
{
  for (int i = 0; i < cidade->qntd_pontos; i++)
  {
    char* codigo_atual = cidade->pontos[i]->codigo;

    if (strcmp(codigo_atual, codigo) == 0)
      return i;
  }
  return -1;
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
	if (minutos <= 0 || strcmp(ponto_a, ponto_b) == 0)
	{
		printf("INVALIDO\n");
		return;
	}

	int a = procurar_indice(cidade, ponto_a);
	int b = procurar_indice(cidade, ponto_b);

	if (a == -1 || b == -1)
	{
		printf("NAOEXISTE\n");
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

void alaga_ou_libera(cidade* cidade, char* ponto_a, char* ponto_b, bool libera)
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

	free(cidade->pontos);
	free(cidade);
}

// Dijkstra
int menor_distancia(int* distancias, bool* visitados, int qntd_pontos)
{
	int menor = -1;

	for (int i = 0; i < qntd_pontos; i++)
	{
		if (!visitados[i] && distancias[i] != INT_MAX)
		{
			if (menor == -1 || distancias[i] < distancias[menor])
				menor = i;
		}
	}
    return menor;
}

int menor_caminho(cidade* cidade, int* anteriores, int* distancias, int origem, int destino, bool buscar_ubs)
{
	int qntd_p = cidade->qntd_pontos;

	bool* visitados = calloc(qntd_p, sizeof(bool));
	verificar_memoria(visitados != NULL);

	for (int i = 0; i < qntd_p; i++)
	{
		anteriores[i] = -1;
		distancias[i] = INT_MAX;
	}

	distancias[origem] = 0;
	int menor = -1;
	
	for (int i = 0; i < qntd_p; i++)
	{
		int i_ponto = menor_distancia(distancias, visitados, qntd_p);

		if (i_ponto == -1)
			break;

		visitados[i_ponto] = true;

		if (i_ponto == destino || (buscar_ubs && cidade->pontos[i_ponto]->UBS))
		{
			menor = i_ponto;
			break;
		}

		for (vizinhanca* ponto = cidade->pontos[i_ponto]->vizinhos; ponto != NULL; ponto = ponto->proximo)
		{
			if (!ponto->trecho->liberado)
				continue;

			int i_vizinho = ponto->vizinho->id;
			int minutos = ponto->trecho->minutos;
			
			if (!visitados[i_vizinho] && distancias[i_ponto] <= INT_MAX - minutos &&
					distancias[i_ponto] + minutos < distancias[i_vizinho])
			{
					distancias[i_vizinho] = distancias[i_ponto] + minutos;
					anteriores[i_vizinho] = i_ponto;
			}
		}
	}

	free(visitados);
	
	return menor;
}
