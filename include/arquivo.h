#ifndef ARQUIVO_H

#define ARQUIVO_H

#include "aluno.h"

int carregar(const char *arquivo, Aluno v[]);
void gravar(const char *arquivo, Aluno v[], int n);

#endif
