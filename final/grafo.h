#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>
  

// Estruturas de dados do grafo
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

// Busca linear por codigo. O indice corresponde ao ID do ponto.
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

  // Expande apenas o vetor de ponteiros, mantendo os pontos nos mesmos enderecos.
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

// Procura uma aresta somente entre os vizinhos do ponto A.
trecho* procurar_trecho(ponto* a, ponto* b)
{
  for (vizinhanca* ponto = a->vizinhos; ponto != NULL; ponto = ponto->proximo)
  {
    if (ponto->vizinho == b)
      return ponto->trecho;
  }
  return NULL;
}
