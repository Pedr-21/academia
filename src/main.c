#include <stdio.h>
#include "validacao.h"
#include "aluno.h"
#include "arquivo.h"

int main(void) {
	Turma t;
	inicializar(&t);
	carregar(ARQUIVO_ALUNOS, &t);
	int opcao;

	do {
		printf("\n=== ACADEMIA ===\n");
		printf("1 - Lista de alunos\n");
		printf("0 - Sair\n");
		opcao = ler_inteiro("Opcao: ", 0, 1);

		switch (opcao) {
			case 1:
				listar(&t);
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
	return 0;
}

