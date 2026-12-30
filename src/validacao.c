#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "validacao.h"

void ler_texto(const char *msg, char *destino, int tam) {
	int c;

	do {
		printf("%s", msg);
		if (fgets(destino, tam, stdin) == NULL) {
			exit(1);
		}
		if (strchr(destino, '\n') == NULL) {
			while ((c = getchar()) != '\n' && c != EOF);
		}
		destino[strcspn(destino, "\n")] = '\0';
	} while (destino[0] == '\0' || strchr(destino, ';') != NULL);
}

int ler_inteiro(const char *msg, int min, int max) {
	char linha[50];
	char sobra;
	int valor;

	while (1) {
		ler_texto(msg, linha, 50);
		if (sscanf(linha, "%d %c", &valor, &sobra) == 1 &&
		    valor >= min && valor <= max) {
			return valor;
		}
		printf("Valor invalido.\n");
	}
}

double ler_real(const char *msg, double min) {
	char linha[50];
	char sobra;
	double valor;

	while (1) {
		ler_texto(msg, linha, 50);
		if (sscanf(linha, "%lf %c", &valor, &sobra) == 1 && valor >= min) {
			return valor;
		}
		printf("Valor invalido. Use ponto, ex: 90.50\n");
	}
}

int eh_plano_valido(const char *plano) {
	return strcmp(plano, "mensal") == 0 || strcmp(plano, "MENSAL") == 0 || strcmp(plano, "Mensal") == 0 ||
           strcmp(plano, "trimestral") == 0 || strcmp(plano, "TRIMESTRAL") == 0 || strcmp(plano, "Trimestral") == 0 ||
           strcmp(plano, "anual") == 0 || strcmp(plano, "ANUAL") == 0 || strcmp(plano, "Anual") == 0;

}
