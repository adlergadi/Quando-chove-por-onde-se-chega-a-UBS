#include "grafo.h" //Biblioteca criada para o grafo

int main(void){

	//Main não trabalhado ainda
	//As funções chamadas aqui são para testar a integridade do grafo e das listas

	grafo* grafo_da_cidade = criar_grafo();//Cria o grafo

	cadastrar_ponto(grafo_da_cidade, grafo_da_cidade -> vertices, "AAA", false);// chamada PONTO
	cadastrar_ponto(grafo_da_cidade, grafo_da_cidade -> vertices, "BBB", false);// chamada PONTO

	cadastrar_trecho(grafo_da_cidade -> arestas, grafo_da_cidade -> vertices, "BBB","AAA",1); //chamda TRECHO

	alaga_ou_libera(grafo_da_cidade -> arestas, grafo_da_cidade -> vertices, "AAAA","BBB",false);// chamda ALAGA ou LIBERA

	libera_grafo(grafo_da_cidade);//Lberado o grafo

	return 0;
}
