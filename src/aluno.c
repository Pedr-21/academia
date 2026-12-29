#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "aluno.h"
#include"validacao.h"

#define CIANO    "\033[36m"
#define VERDE    "\033[32m"
#define VERMELHO "\033[31m"
#define NORMAL   "\033[0m"
#define AMARELO  "\033[33m"


int inicializar(Turma *t){
	t -> v = malloc(CAP_INICIAL * sizeof(Aluno));
	if(t -> v == NULL){
		t -> n = 0;
		t -> cap = 0;
		return 0;
	}
	t -> n = 0;
	t -> cap = CAP_INICIAL;
       return 1;
}

void liberar (Turma *t){
	free(t -> v);
	t -> v = NULL;
	t -> n = 0;
	t -> cap = 0;
}

int garantir_capacidade(Turma *t){
	if (t -> n < t -> cap){
		return 1;
	}
	int nova_cap = t -> cap * 2;
	Aluno *novo = realloc(t -> v, nova_cap * sizeof(Aluno));
	if(novo == NULL){
		return 0;
	}
	t -> v = novo;
	t -> cap = nova_cap;
	return 1;
}

 int buscar(const Turma *t, int matricula){
	 for(int i = 0; i < t -> n; i++){
		 if(t -> v[i].matricula == matricula){
			 return i;
		 }
	 }
	 return -1;
 }

static int proxima_matricula(const Turma *t) {
	int maior = 0;
	for(int i = 0; i < t->n; i++) {
		if (t->v[i].matricula > maior) {
			maior = t->v[i].matricula;
		}
	}
	return maior + 1;
}

int cadastrar(Turma *t){
	if(!garantir_capacidade(t)){
		return 0;
	}

	Aluno a;

	int sugestao = proxima_matricula(t);
	printf("Sugestao de matricula: %d\n", sugestao);
	
	do {
		a.matricula = ler_inteiro("Matrícula (0 para cancelar): ", 0, 999999);
		if(a.matricula ==0){
			return 0;
		}

        	if (buscar(t, a.matricula)!= -1) {
		printf("Matrícula já cadastrada! Sugestao de matricula: %d\n", sugestao);
		}
		
	} while(buscar(t, a.matricula) != -1);

	ler_texto("Nome (0 para cancelar): ", a.nome, TAM_NOME);
	if(strcmp(a.nome, "0") == 0){
		return 0;
	}

	a.idade = ler_inteiro("Idade (So serao aceitos alunos entre 12 e 100 anos!): ", 12, 100);
	if(a.idade == 0){
		return 0;	
	}
	do{
		ler_texto("Plano (mensal, trimestral ou anual | 0 para cancelar): ", a.plano, TAM_PLANO);
		if (strcmp(a.plano, "0") == 0){
			return 0;
		}
		if(!eh_plano_valido(a.plano)){
			printf("Plano inválido\n");
		}
	}while(!eh_plano_valido(a.plano));
	a.valor = ler_real("Valor (-1 para cancelar): ", -1);
	if(a.valor <0){
		return 0;
	}
	t -> v[t -> n] = a;
	t -> n++;
	return 1;
}

void listar(const Turma *t){
	printf("%-6s %-30s %-5s %-12s %10s\n", "Matr.", "Nome", "Idade", "Plano", "Valor");
	for(int i = 0; i < t -> n; i++){
		printf("%-6d %-30s %-5d %-12s %10.2f\n",
				t -> v[i].matricula, t -> v[i].nome, t -> v[i].idade, t -> v[i].plano, t ->v[i].valor);
	}
}
int alterar(Turma *t, int matricula){
	int i = buscar(t, matricula);
	if(i == -1){
		return 0;
	}

	Aluno temp = t->v[i];
	int opcao;
	int alterou = 0;

	do {
		printf("\n--- DADOS ATUAIS ---\n");
		printf("Matricula: %d\n", temp.matricula);
		printf("1 - Nome:  %s\n", temp.nome);
		printf("2 - Idade: %d\n", temp.idade);
		printf("3 - Plano: %s\n", temp.plano);
		printf("4 - Valor: %.2f\n", temp.valor);
		printf("5 - Alterar todos os campos\n");
		printf("0 - Finalizar / Voltar\n");

		opcao = ler_inteiro("O que deseja alterar? ", 0, 5);

		switch (opcao) {
		case 1:
			ler_texto("Novo nome (0 para cancelar): ", temp.nome, TAM_NOME);
			if (strcmp(temp.nome, "0") == 0) {
				strcpy(temp.nome, t->v[i].nome);
				printf("Alteracao de nome cancelada.\n");
			} else {
				alterou = 1;
			}
			break;

		case 2: {
			int nova_idade = ler_inteiro("Nova idade (0 para cancelar): ", 0, 150);
			if (nova_idade == 0) {
				printf("Alteracao de idade cancelada.\n");
			} else {
				temp.idade = nova_idade;
				alterou = 1;
			}
			break;
		}

		case 3: {
			char novo_plano[TAM_PLANO];
			do {
				ler_texto("Novo plano (mensal, trimestral ou anual | 0 para cancelar): ", novo_plano, TAM_PLANO);
				if (strcmp(novo_plano, "0") == 0) {
					printf("Alteracao de plano cancelada.\n");
					break;
				}
				if (!eh_plano_valido(novo_plano)) {
					printf("Plano invalido\n");
				}
			} while (!eh_plano_valido(novo_plano));

			if (strcmp(novo_plano, "0") != 0) {
				strcpy(temp.plano, novo_plano);
				alterou = 1;
			}
			break;
		}

		case 4: {
			double novo_valor = ler_real("Novo valor (-1 para cancelar): ", -1);
			if (novo_valor < 0) {
				printf("Alteracao de valor cancelada.\n");
			} else {
				temp.valor = novo_valor;
				alterou = 1;
			}
			break;
		}

		case 5: {
			Aluno backup = temp;

			ler_texto("Novo nome (0 para cancelar): ", temp.nome, TAM_NOME);
			if (strcmp(temp.nome, "0") == 0) {
				temp = backup;
				printf("Alteracao cancelada.\n");
				break;
			}

			temp.idade = ler_inteiro("Nova idade: ", 0, 150);
			if (temp.idade == 0) {
				temp = backup;
				printf("Alteracao cancelada.\n");
				break;
			}

			do {
				ler_texto("Novo plano (mensal, trimestral ou anual): ", temp.plano, TAM_PLANO);
				if (strcmp(temp.plano, "0") == 0) {
					break;
				}
				if (!eh_plano_valido(temp.plano)) {
					printf("Plano invalido\n");
				}
			} while (!eh_plano_valido(temp.plano));

			if (strcmp(temp.plano, "0") == 0) {
				temp = backup;
				printf("Alteracao cancelada.\n");
				break;
			}

			temp.valor = ler_real("Novo valor: ", -1);
			if (temp.valor < 0) {
				temp = backup;
				printf("Alteracao cancelada.\n");
				break;
			}

			alterou = 1;
			break;
		}

		case 0:
			break;
		}

	} while (opcao != 0);

	if (alterou) {
		t->v[i] = temp;
		return 1;
	}

	return 0;
	}
	

int excluir(Turma *t, int matricula){
	int i = buscar(t, matricula);
	if(i == -1){
		return 0;
	}
	for(int k= i; k < t -> n - 1; k++){
		t -> v[k] = t -> v[k +1];
	}
	t -> n--;
	return 1;
}

double total_plano(const Turma *t, const char *plano){
	double total = 0;
	for(int i = 0; i < t-> n; i++){
		if(strcmp(t -> v[i].plano, plano) == 0){
			total += t -> v[i].valor;
		}
	}
	return total;
}

void consultar_plano(const Turma *t, const char *plano){
	int achou = 0;
	for(int i = 0; i < t -> n; i++){
		if(strcmp(t -> v[i].plano, plano) == 0){
			printf("%-6d %-30s %-5d %-12s %10.2f\n",
					t ->v[i].matricula, t -> v[i].nome, t ->v[i].idade, t ->v[i].plano, t ->v[i].valor);
			achou = 1;
		}
	}
	if(!achou){
		printf("Nenhum aluno neste plano\n");
	}
	printf("Total: %.2f\n", total_plano(t, plano));
}

void resumo_financeiro(const Turma *t) {
	const char *planos[] = {"mensal", "trimestral", "anual"};
	double geral = 0;

	printf(CIANO "\n===== RESUMO FINANCEIRO =====\n\n" NORMAL);

	printf("Total de alunos: " VERDE "%d\n\n" NORMAL, t->n);
	printf(AMARELO "%-12s %6s %12s\n" NORMAL, "Plano", "Alunos", "Valor");

	for (int p = 0; p < 3; p++) {
		int qtd = 0;
		for (int i = 0; i < t->n; i++) {
			if (strcmp(t->v[i].plano, planos[p]) == 0) {
				qtd++;
			}
		}

		double total = total_plano(t, planos[p]);
		geral += total;

		printf("%-12s %6d " VERDE "%12.2f\n" NORMAL, planos[p], qtd, total);
		}

	printf("\n" VERDE "Total geral: R$ %.2f\n" NORMAL, geral);
}

void ordenar(Turma *t, int ordem) {
	for (int i = 0; i < t->n - 1; i++) {
		for (int j = i + 1; j < t->n; j++) {
			int trocar;

			if(ordem == 1) {
				trocar = t -> v[i].matricula > t -> v[j].matricula;
			} else if (ordem == 2) {
				trocar = strcmp(t -> v[i].nome, t -> v[j].nome) > 0;
			} else { 
				trocar = t -> v[i].valor < t->v[j].valor;
			}

			if (trocar) {
				Aluno aux = t->v[i];
				t -> v[i] = t->v[j];
				t-> v[j] = aux;
			}
		}
	}
}
