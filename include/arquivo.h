#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "aluno.h"

int carregar(Turma *t, const char *nome);
int salvar (const Turma *t, const char *nome);

#endif
