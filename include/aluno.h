#ifndef ALUNO_H
#define ALUNO_H

#define TAM_NOME 51
#define TAM_PLANO 16
#define CAP_INICIAL 4

typedef struct{
	int matricula;
	char nome[TAM_NOME];
	int idade;
	char plano[TAM_PLANO];
	double valor;
	double peso;
	double altura;
	char sexo;
} Aluno;

typedef struct{
	Aluno *v;
	int n; 
	int cap;
} Turma;

int inicializar(Turma *t);
void liberar(Turma *t);
int garantir_capacidade(Turma *t);
int cadastrar(Turma *t);
void listar(const Turma *t);
int buscar(const Turma *t, int matricula);
int alterar(Turma *t, int matricula);
int excluir(Turma *t, int matricula);
double total_plano(const Turma *t, const char *plano);
void consultar_plano(const Turma *t, const char *plano);
void resumo_financeiro(const Turma *t);
void ordenar(Turma *t, int escolha);
void recomendar_treino(const Turma *t, int matricula);

#endif

