#ifndef ARQUIVO_H

#define ARQUIVO_H

#include "aluno.h"

#define ARQUIVO_ALUNOS "dados/alunos.txt"

int carregar(const char *arquivo, Turma *t);
int gravar(const char *arquivo, const Turma *t);

#endif
