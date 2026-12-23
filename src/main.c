#include <stdio.h>
#include "aluno.h"
#include "arquivo.h"

static void listar(const Aluno v[], int n) {
	if(n == 0) {
		printf("Nenhum aluno cadastrado.\n");
		return;
	} 
	for(int i = 0; i < n; i++) {
		printf("%d) %s | %d anos\n", i + 1, v[i].nome, v[i].idade); 
	}
}

int main(void) {
	Aluno alunos[MAX_ALUNOS];
	int n = carregar(ARQUIVO_ALUNOS, alunos, MAX_ALUNOS);
	int opcao;

	do {
		printf("\n=== ACADEMIA ===\n");
		printf("1 - Lista de alunos\n");
		printf("0 - Sair\n");
		opcao = ler_inteiro("Opcao: ");

		switch (opcao) {
			case 1:
				listar(alunos, n);
				break;
			case 0:
				break;
			default:
				printf("Opcao invalida.\n");
		}
	} while(opcao != 0);

	if (!gravar(ARQUIVO_ALUNOS, alunos, n)) {
		printf("Erro ao gravar os dados.\n");
		return 1;
	}
	return 0;
}

