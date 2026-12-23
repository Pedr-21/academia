#ifndef ARQUIVO_H

#define ARQUIVO_H

#include "aluno.h"

int carregar(const char *arquivo, Aluno v[], int max);
void gravar(const char *arquivo, const Aluno v[], int n);

#endif
