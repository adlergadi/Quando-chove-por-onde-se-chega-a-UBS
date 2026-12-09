#include "grafo.h" //Biblioteca criada para o grafo
#include <ctype.h> //Espaços em branco
#include <string.h> //Comparação entre strings
#include <time.h>// Calcular o tempo do programa
#include <sys/stat.h> //Consultar e manipular arquivos
#include <errno.h> //Identificar motivo de erro
//Identifica compilação no windows
#ifdef _WIN32 
#include <direct.h>
#include <windows.h>
#include <psapi.h>
#endif

#define VERSAO_PROGRAMA "final"

typedef struct {

	char* comando;
	char* codigo_1;
	char* codigo_2;
	int minutos;

} entrada;

FILE* abrir_medicao(void)
{
	// Cria a pasta caso ainda não exista
	#ifdef _WIN32
		int resultado = _mkdir("medicoes");
	#else
    int resultado = mkdir("medicoes", 0755);
	#endif
    
	if (resultado == -1 && errno != EEXIST)
	{
		perror("Erro ao criar pasta medicoes");
		return NULL;
	}

	FILE* arquivo = fopen("medicoes/medicao.csv", "a+");

	if (arquivo == NULL)
	{
		perror("Erro ao abrir arquivo CSV");
		return NULL;
	}

	// Posiciona o cursor no final do arquivo
	fseek(arquivo, 0, SEEK_END);

	// Escreve o cabecalho somente se estiver vazio
	if (ftell(arquivo) == 0)
	{
		fprintf(arquivo,"Arquivo;Versao;Execucao;Tempo_ms;Memoria_MB\n");
	}

	return arquivo;
}

//Lê a memória residente do processo a partir do /proc (Linux)
double obter_memoria_mb(void)
{
	#ifdef _WIN32
		PROCESS_MEMORY_COUNTERS memoria;

		if (!GetProcessMemoryInfo(GetCurrentProcess(), &memoria, sizeof(memoria)))
			return -1.0;

		return memoria.WorkingSetSize / (1024.0 * 1024.0);
	
	#else
		FILE* status = fopen("/proc/self/status", "r");

		if (status == NULL)
			return -1.0;

		char linha[256];
		double memoria_mb = -1.0;

		while (fgets(linha, sizeof linha, status) != NULL)
		{
			if (strncmp(linha, "VmRSS:", 6) == 0)
			{
				long kb = 0;
				sscanf(linha + 6, "%ld", &kb);
				memoria_mb = kb / 1024.0;
				break;
			}
		}

		fclose(status);

		return memoria_mb;
	#endif
}

int main(void){
	
	//Cria o grafo
	cidade* grafo_da_cidade = criar_cidade();
	
	//Manipulação de arquivos
	char nome_do_arquivo[100];
	printf("Por favor, digite o nome do arquivo da carga!");
	printf("\n-> ");
	scanf("%s", nome_do_arquivo);

	//Marca o início da medição
	struct timespec inicio;
	clock_gettime(CLOCK_MONOTONIC, &inicio);

	FILE* carga = fopen(nome_do_arquivo,"r");
	
	if (carga == NULL)
	{
		printf("Arquivo não encontrado\n");
		exit(1);
	}
	
	FILE* medicao = abrir_medicao();
	
	entrada* entrada_aq = calloc(1,sizeof(entrada));
	entrada_aq -> comando  = calloc(100,sizeof(char));
	entrada_aq -> codigo_1 = calloc(100,sizeof(char));
	entrada_aq -> codigo_2 = calloc(100,sizeof(char));

	//Buffer de leitura de uma linha inteira
	char linha[256];

	while (fgets(linha, sizeof linha, carga) != NULL)
	{
		//Tratamento para observar se a linha é elegível para o programa
		size_t n = strlen(linha);
		while (n > 0 && (linha[n-1] == '\n' || linha[n-1] == '\r'))
			linha[--n] = '\0';

		if (n == 0 || strspn(linha, " \t") == n)
			continue;

		if (linha[0] == '#')
			continue;

		sscanf(linha, "%99s", entrada_aq -> comando);

		if(strcmp((entrada_aq -> comando),"PONTO") == 0)
		{
			char flag[100] = {0};

			sscanf(linha, "%*s %99s %99s",
				entrada_aq -> codigo_1, flag);

			bool se_eh_UBS = (strcmp(flag, "UBS") == 0);

			cadastrar_ponto(grafo_da_cidade,
				entrada_aq -> codigo_1, se_eh_UBS);

			//cadastrar_ponto copia o código, então o buffer pode ser liberado
			free(entrada_aq -> codigo_1);
			entrada_aq -> codigo_1 = calloc(100,sizeof(char));
		}

		else if (strcmp((entrada_aq -> comando),"TRECHO") == 0)
		{
			sscanf(linha, "%*s %99s %99s %d",
				entrada_aq -> codigo_1,
				entrada_aq -> codigo_2,
				&entrada_aq -> minutos);

			cadastrar_trecho(grafo_da_cidade,
				entrada_aq -> codigo_1, entrada_aq -> codigo_2,
				entrada_aq -> minutos);

			free(entrada_aq -> codigo_1);
			entrada_aq -> codigo_1 = calloc(100,sizeof(char));
			free(entrada_aq -> codigo_2);
			entrada_aq -> codigo_2 = calloc(100,sizeof(char));
		}

		else if (strcmp((entrada_aq -> comando),"ALAGA") == 0 ||
			 strcmp((entrada_aq -> comando),"LIBERA") == 0)
		{
			_Bool libera = false;

			if(strcmp(entrada_aq -> comando, "LIBERA") == 0)
				libera = true;

			sscanf(linha, "%*s %99s %99s",
				entrada_aq -> codigo_1,
				entrada_aq -> codigo_2);

			alagar_ou_liberar(grafo_da_cidade,
				entrada_aq -> codigo_1,
				entrada_aq -> codigo_2, libera);

			free(entrada_aq -> codigo_1);
			entrada_aq -> codigo_1 = calloc(100,sizeof(char));
			free(entrada_aq -> codigo_2);
			entrada_aq -> codigo_2 = calloc(100,sizeof(char));
		}

		else if (strcmp((entrada_aq -> comando),"PASSOS") == 0)
		{
			sscanf(linha, "%*s %99s %99s",
				entrada_aq -> codigo_1,
				entrada_aq -> codigo_2);

			consultar_caminho(grafo_da_cidade,
				entrada_aq -> codigo_1,
				entrada_aq -> codigo_2, true, false);

			free(entrada_aq -> codigo_1);
			entrada_aq -> codigo_1 = calloc(100,sizeof(char));
			free(entrada_aq -> codigo_2);
			entrada_aq -> codigo_2 = calloc(100,sizeof(char));
		}

		else if (strcmp((entrada_aq -> comando),"TEMPO") == 0)
		{
			sscanf(linha, "%*s %99s %99s",
				entrada_aq -> codigo_1,
				entrada_aq -> codigo_2);

			consultar_caminho(grafo_da_cidade,
				entrada_aq -> codigo_1,
				entrada_aq -> codigo_2, false, false);

			free(entrada_aq -> codigo_1);
			entrada_aq -> codigo_1 = calloc(100,sizeof(char));
			free(entrada_aq -> codigo_2);
			entrada_aq -> codigo_2 = calloc(100,sizeof(char));
		}

		else if (strcmp((entrada_aq -> comando),"ROTA") == 0)
		{
			sscanf(linha, "%*s %99s %99s",
				entrada_aq -> codigo_1,
				entrada_aq -> codigo_2);

			consultar_caminho(grafo_da_cidade,
				entrada_aq -> codigo_1,
				entrada_aq -> codigo_2, false, true);

			free(entrada_aq -> codigo_1);
			entrada_aq -> codigo_1 = calloc(100,sizeof(char));
			free(entrada_aq -> codigo_2);
			entrada_aq -> codigo_2 = calloc(100,sizeof(char));
		}

		else if (strcmp((entrada_aq -> comando),"UBSPROX") == 0)
		{
			sscanf(linha, "%*s %99s",
				entrada_aq -> codigo_1);

			consultar_ubsprox(grafo_da_cidade, entrada_aq -> codigo_1);

			free(entrada_aq -> codigo_1);
			entrada_aq -> codigo_1 = calloc(100,sizeof(char));
		}

		else if (strcmp((entrada_aq -> comando),"ISOLADOS") == 0)
		{
			identificar_isolados(grafo_da_cidade);
		}

		free(entrada_aq -> comando);
		entrada_aq -> comando = calloc(100,sizeof(char));
	}

	fclose(carga);

	// Formato: entrada para medicao
	if (medicao != NULL)
	{
		
		int execucao = 0;	
		char caractere; 

		for (int i = 0; (caractere = fgetc(medicao)) != EOF; ++i){
		
			if (caractere == '\n')
				++execucao;
		}
		
		struct timespec fim;
		clock_gettime(CLOCK_MONOTONIC, &fim);

		double tempo_ms = (fim.tv_sec - inicio.tv_sec) * 1000.0
						+ (fim.tv_nsec - inicio.tv_nsec) / 1000000.0;

		double memoria_mb = obter_memoria_mb();

		fprintf(medicao, "%s;%s;%d;%.3f;%.2f\n",
			nome_do_arquivo, VERSAO_PROGRAMA, execucao,tempo_ms, memoria_mb);
			
		fclose(medicao);
	}


	free(entrada_aq -> comando);
	free(entrada_aq -> codigo_1);
	free(entrada_aq -> codigo_2);
	free(entrada_aq);

	liberar_cidade(grafo_da_cidade);//Liberado o grafo
	
	return 0;
}
