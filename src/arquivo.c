#include <stdio.h>
#include "arquivo.h"

int carregar(const char *arquivo, Turma *t) {
	Aluno a;
	FILE *f = fopen(arquivo, "r");

	if (f == NULL) {
		return 0;
	}
	while (fscanf(f, "%d;%50[^;];%d;%15[^;];%lf",
	              &a.matricula, a.nome, &a.idade, a.plano, &a.valor) == 5) {
		if (!garantir_capacidade(t)) {
			fclose(f);
			return 0;
		}
		t->v[t->n] = a;
		t->n++;
	}
	fclose(f);
	return 1;
}

int gravar(const char *arquivo, const Turma *t) {
	int i;
	FILE *f = fopen(arquivo, "w");

	if (f == NULL) {
		return 0;
	}
	for (i = 0; i < t->n; i++) {
		fprintf(f, "%d;%s;%d;%s;%.2f\n", t->v[i].matricula, t->v[i].nome,
		        t->v[i].idade, t->v[i].plano, t->v[i].valor);
	}
	fclose(f);
	return 1;
}
