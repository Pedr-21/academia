#ifndef VALIDACAO_H
#define VALIDACAO_H

 int ler_inteiro(const char *msg, int min, int max);
 double ler_real(const char *msg, double min);
 void ler_texto(const char *msg, char *destino, int tam);
 int eh_plano_valido(const char *plano);

#endif
