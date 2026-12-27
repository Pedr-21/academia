#include <stdio.h>
#include "validacao.h"
#include "aluno.h"
#include "arquivo.h"

#define CIANO "\033[36m"
#define VERDE "\033[32m"
#define NORMAL "\033[0m"

static void pausar(void) {
	int c;
	printf("\nPressione Enter para continuar...");
	while ((c = getchar()) != '\n' && c != EOF);
}

int main(void) {
	Turma t;
	inicializar(&t);
	carregar(ARQUIVO_ALUNOS, &t);
	int opcao;
	int matricula, i;
	char plano[TAM_PLANO];
	
	printf(CIANO "\n==========================\n");
	printf("   SISTEMA DA ACADEMIA\n");
	printf("  Controle de alunos e planos\n");
	printf("============================\n" NORMAL);
	printf("Alunos cadastrados: %d\n", t.n);
	pausar();

	do {
		printf(CIANO "\n============= MENU ==============\n" NORMAL);
		printf(VERDE " CADASTRO\n" NORMAL);
		printf("1 - Cadastrar\n");
	        printf("2 - Alterar\n");
         	printf("3 - Excluir\n");
		printf(VERDE " CONSULTAS\n" NORMAL);
        	printf("4 - Listar\n");
	        printf("5 - Buscar\n");
	        printf("6 - Consultar plano\n");
		printf("\n0 - Sair\n");
		printf(CIANO "===================================\n" NORMAL);
          	opcao = ler_inteiro("Opcao: ", 0, 6);
		
		

		
		switch (opcao) {
			case 1:
				cadastrar(&t);
				break;
			
			case 2:
				matricula = ler_inteiro("Matricula: ", 1, 999999);
				alterar(&t, matricula);
				break;
			
			case 3:
				matricula = ler_inteiro("Matricula: ", 1, 999999);
				excluir(&t, matricula);
				break;

			case 4: 
				listar(&t);
				break;


			case 5:
				matricula = ler_inteiro("Matricula: ", 1, 999999);
				i = buscar(&t, matricula);
				if (i == -1) {
					printf("Aluno nao encontrado.\n");
				} else {
					printf("%s | %s\n", t.v[i].nome, t.v[i].plano);
				}
				break;

			case 6:
				ler_texto("Plano: ", plano, TAM_PLANO);
				consultar_plano(&t, plano);
				break;

			case 0:
				break;
			default:
				printf("Opcao invalida.\n");
		}

		if (opcao != 0) {
			pausar();
		}

	} while(opcao != 0);

	if (!gravar(ARQUIVO_ALUNOS, &t)) {
		printf("Erro ao gravar os dados.\n");
		liberar(&t);
		return 1;
	}

	liberar(&t);
	printf("Dados salvos. Ate logo!\n");
	return 0;
}

