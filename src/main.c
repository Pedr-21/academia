#include <stdio.h>
#include "validacao.h"
#include "aluno.h"
#include "arquivo.h"

int main(void) {
	Turma t;
	inicializar(&t);
	carregar(ARQUIVO_ALUNOS, &t);
	int opcao;
	int matricula, i;
	char plano[TAM_PLANO];

	do {
		printf("\n==========================\n");
		printf("   SISTEMA DA ACADEMIA\n");
		printf("============================\n");
		printf("1 - Lista\n");
		printf("2 - Cadastrar\n");
		printf("3 - Buscar\n");
		printf("4 - Alterar\n");
		printf("5 - Excluir\n");
		printf("6 - Consultar plano\n");
		printf("0 - Sair\n");
		opcao = ler_inteiro("Opcao: ", 0, 6);

		switch (opcao) {
			case 1:
				listar(&t);
				break;

			case 2:
				cadastrar(&t);
				break;

			case 3: 
				matricula = ler_inteiro("Matricula: ", 1, 99999);
				i = buscar(&t, matricula);
				if(i == -1) {
					printf("Aluno nao encontrado.\n");
				} else {
						       printf("%s | %s\n", t.v[i].nome, t.v[i].plano);
					       }
				break;
			
			case 4:
				matricula = ler_inteiro("Matricula: ", 1, 99999);
				alterar(&t, matricula);
				break;
			
			case 5:
				matricula = ler_inteiro("Matricula: ", 1, 99999);
				excluir(&t, matricula);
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

