#ifndef ARQUIVO_H

#define ARQUIVO_H

#include "aluno.h"

#define ARQUIVOS_ALUNOS "dados/alunos.txt"

int carregar(const char *arquivo, Turma *t);
void gravar(const char *arquivo, const Turma *t);

#endif
