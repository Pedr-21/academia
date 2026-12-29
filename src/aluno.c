#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "aluno.h"
#include"validacao.h"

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
		a.matricula = ler_inteiro("matrícula: ", 1, 999999);

        	if (buscar(t, a.matricula)!= -1) {
		printf("Matrícula já cadastrada! Sugestao de matricula: %d\n", sugestao);
		}
		
	} while(buscar(t, a.matricula) != -1);

	ler_texto("Nome: ", a.nome, TAM_NOME);

	a.idade = ler_inteiro("Idade: ", 1, 150);
	do{
		ler_texto("Plano (mensal, trimestral ou anual): ", a.plano, TAM_PLANO);
		if(!eh_plano_valido(a.plano)){
			printf("Plano inválido\n");
		}
	}while(!eh_plano_valido(a.plano));
	a.valor = ler_real("Valor: ", 0);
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
int alterar (Turma *t, int matricula){
	int i = buscar(t, matricula);
	if(i == -1){
	return 0;
	}
	ler_texto("Novo nome: ", t -> v[i].nome, TAM_NOME);
	t -> v[i].idade = ler_inteiro("Nova idade: ", 1 , 150);
        do{
		ler_texto("Novo plano: ", t -> v[i].plano, TAM_PLANO);
		if(!eh_plano_valido(t -> v[i].plano)){
		printf("Plano inválido\n");
		}
        }while(!eh_plano_valido(t -> v[i].plano));
        t -> v[i].valor = ler_real("Novo valor: ", 0);
	return 1;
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

	printf("\n===== RESUMO FINANCEIRO =====\n");
	printf("Total de alunos: %d\n\n", t->n);
	printf("%-12s %6s %12s\n", "Plano", "Alunos", "Valor");

	for (int p = 0; p < 3; p++) {
		int qtd = 0;
		for (int i = 0; i < t->n; i++) {
			if (strcmp(t->v[i].plano, planos[p]) == 0) {
					qtd++;
			}
		}
		double total = total_plano(t, planos[p]); 
		geral += total;
		printf("%-12s %6d %12.2f\n", planos[p], qtd, total);
	}
	printf("\nTotal geral: R$ %.2f\n", geral);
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
