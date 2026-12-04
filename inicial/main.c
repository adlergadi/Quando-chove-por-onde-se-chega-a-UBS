#include "grafo.h" //Biblioteca criada para o grafo
#include <string.h>

int main(void){

	grafo* grafo_da_cidade = criar_grafo();//Cria o grafo
	
	FILE* arquivo = fopen("arquivo","r");
	char* caractere = malloc(sizeof(char));
	char buffer[100];	
	unsigned q_linhas = 0;

	for (int i = 0; (*caractere = fgetc(arquivo)) != EOF; i++){
	
		if( *caractere == '\n')
			++q_linhas;
	}

	free(caractere);

	fseek(arquivo,0,SEEK_SET);
	fclose(arquivo);

	//Menu
	do{
		if (strcmp(buffer,"PONTO") == 0)
			printf("PONTO");

		cadastrar_ponto(grafo_da_cidade, grafo_da_cidade -> vertices, "AAA", false);// chamada PONTO
		cadastrar_ponto(grafo_da_cidade, grafo_da_cidade -> vertices, "BBB", false);// chamada PONTO
		cadastrar_trecho(grafo_da_cidade -> arestas, grafo_da_cidade -> vertices, "BBB","AAA",1); //chamda TRECHO
		alaga_ou_libera(grafo_da_cidade -> arestas, grafo_da_cidade -> vertices, "AAAA","BBB",false);// chamda ALAGA ou LIBERA

		--q_linhas;
	}while(q_linhas > 0);

	libera_grafo(grafo_da_cidade);//Lberado o grafo
	
	return 0;
}
