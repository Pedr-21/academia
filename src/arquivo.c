#include <stdio.h>
#include "arquivo.h"

int carregar(const char *arquivo, Turma *t) {
	Aluno a;

	FILE *f = fopen(arquivo, "r");

	if (f == NULL) {
		return 0;
	}
	while (fscanf(f, "%d;%50[^;];%d;%15[^;];%lf;%lf;%lf;%c",
	              &a.matricula, a.nome, &a.idade, a.plano, &a.valor,
		      &a.peso, &a.altura, &a.sexo) == 8) {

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
		fprintf(f, "%d;%s;%d;%s;%.2f;%.1f;%.2f;%c\n", 
				t->v[i].matricula, t->v[i].nome, t->v[i].idade, 
				t->v[i].plano, t->v[i].valor, t->v[i].valor, t->v[i].peso,
				t->v[i].altura, t->v[i].sexo);
	}

	fclose(f);
	return 1;
}
