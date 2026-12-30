#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "aluno.h"
#include"validacao.h"

#define CIANO    "\033[36m"
#define VERDE    "\033[32m"
#define VERMELHO "\033[31m"
#define NORMAL   "\033[0m"
#define AMARELO  "\033[33m"



int inicializar(Turma *t){
	t -> v = malloc(CAP_INICIAL * sizeof(Aluno));
	if(t -> v == NULL){
		t -> n = 0;
		t -> cap = 0;
		return 0;
	}
	t -> n = 0;
	t -> cap = CAP_INICIAL;
       return 1;
}

void liberar (Turma *t){
	free(t -> v);
	t -> v = NULL;
	t -> n = 0;
	t -> cap = 0;
}

int garantir_capacidade(Turma *t){
	if (t -> n < t -> cap){
		return 1;
	}
	int nova_cap = t -> cap * 2;
	Aluno *novo = realloc(t -> v, nova_cap * sizeof(Aluno));
	if(novo == NULL){
		return 0;
	}
	t -> v = novo;
	t -> cap = nova_cap;
	return 1;
}

 int buscar(const Turma *t, int matricula){
	 for(int i = 0; i < t -> n; i++){
		 if(t -> v[i].matricula == matricula){
			 return i;
		 }
	 }
	 return -1;
 }

static int proxima_matricula(const Turma *t) {
	int maior = 0;
	for(int i = 0; i < t->n; i++) {
		if (t->v[i].matricula > maior) {
			maior = t->v[i].matricula;
		}
	}
	return maior + 1;
}

static int ler_fisico(Aluno *a) {
    char s[4];

    do {
	    a->peso = ler_real("Peso em kg (0 para cancelar): ", 0);
	    if (a->peso == 0) return 0;
	    if (a->peso < 30.00) {
		    printf(VERMELHO "Peso abaixo do permitido!\n" NORMAL);
	    } else if (a->peso > 400.0) {
		    printf(VERMELHO "Peso acima do permitido!\n" NORMAL);
	    }
    } while (a->peso < 30.00 || a->peso > 400.0);

    do {
        a->altura = ler_real("Altura em metros, exemplo 1.80 (0 para cancelar): ", 0);
        if (a->altura == 0) return 0;
	if (a->altura < 1.10) {
		    printf(VERMELHO "Altura abaixo do permitido!\n" NORMAL);
	} else if (a->altura > 3.50) {
		    printf(VERMELHO "Altura acima do permitido!\n" NORMAL);
	}
    } while (a->altura < 1.10 || a->altura > 3.50);

    do {
        ler_texto("Sexo (M/F, 0 para cancelar): ", s, 4);
        if (strcmp(s, "0") == 0) return 0;

	if (s[0] == 'm') s[0] = 'M';
	if (s[0] == 'f') s[0] = 'F';

	if (strcmp(s, "M") != 0 && strcmp(s, "F") != 0) {
		printf(VERMELHO "Sexo invalido! Digite apenas M ou F.\n" NORMAL);
	}
    } while (strcmp(s, "M") != 0 && strcmp(s, "F") != 0);

    a->sexo = s[0];
    return 1;
}


int cadastrar(Turma *t){

	if(!garantir_capacidade(t)){
		return 0;
	}

	Aluno a;

	int sugestao = proxima_matricula(t);
	printf("Sugestao de matricula: %d\n", sugestao);
	
	do {
		a.matricula = ler_inteiro("Matrícula (0 para cancelar): ", 0, 999999);
		if(a.matricula ==0){
			return 0;
		}

        	if (buscar(t, a.matricula)!= -1) {
		printf("Matrícula já cadastrada! Sugestao de matricula: %d\n", sugestao);
		}
		
	} while(buscar(t, a.matricula) != -1);

	int valido; 
	do {
		ler_texto("Nome (0 para cancelar): ", a.nome, TAM_NOME);
		if(strcmp(a.nome, "0") == 0){
			return 0;
		}

		valido = 1;
		int tem_letra = 0;

		for (int i = 0; a.nome[i] != '\0'; i++) {
			char c = a.nome[i];
			if((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
				tem_letra = 1;
			} else if (c != ' ') {
				valido = 0;
				break;
			}
		}

		if(!valido || !tem_letra) {
			valido = 0;
			printf(VERMELHO "Nome invalido! use apenas letras e espacos.\n" NORMAL);
		}
	} while (!valido);

	do {
		a.idade = ler_inteiro("Idade (So serao aceitos alunos entre 12 e 100 anos!): ", -9999, 9999);
		if(a.idade < 12 ){
			printf(VERMELHO "Essa idade esta abaixo do permitido!\n" NORMAL);
		} else if(a.idade > 100) {
			printf(VERMELHO "Essa idade esta acima do permitido!\n" NORMAL);
		}

	} while (a.idade < 12 || a.idade > 100);


	do{
		ler_texto("Plano (mensal, trimestral ou anual | 0 para cancelar): ", a.plano, TAM_PLANO);
		if (strcmp(a.plano, "0") == 0){
			return 0;
		}
		if(!eh_plano_valido(a.plano)){
			printf(VERMELHO "Plano invalido!\n" NORMAL);
		}

	}while(!eh_plano_valido(a.plano));
	
	if (strcmp(a.plano, "mensal") == 0 || strcmp(a.plano, "MENSAL") == 0 || strcmp(a.plano, "Mensal") == 0) {
		a.valor = 110.00;
	} else if (strcmp(a.plano, "trimestral") == 0 || strcmp(a.plano, "TRIMESTRAL") == 0 || strcmp(a.plano, "Trimestral") == 0) {
		a.valor = 290.00;
	} else if (strcmp(a.plano, "anual") == 0 || strcmp(a.plano, "ANUAL") == 0 || strcmp(a.plano, "Anual") == 0) {
		a.valor = 950.00;
	}

	printf(VERDE "Valor do plano (%s): R$ %.2f\n" NORMAL, a.plano, a.valor);
	if(!ler_fisico(&a)) return 0;

	t -> v[t -> n] = a;
	t -> n++;
	return 1;
}

void listar(const Turma *t){
	printf("%-6s %-30s %-5s %-12s %10s\n", "Matr.", "Nome", "Idade", "Plano", "Valor");
	for(int i = 0; i < t -> n; i++){
		printf("%-6d %-30s %-5d %-12s %10.2f\n",
				t -> v[i].matricula, t -> v[i].nome, t -> v[i].idade, t -> v[i].plano, t ->v[i].valor);
	}
}
int alterar(Turma *t, int matricula){
	int i = buscar(t, matricula);
	if(i == -1){
		return 0;
	}

	Aluno temp = t->v[i];
	int opcao;
	int alterou = 0;
	 
    do {
		printf(VERDE "\n--- DADOS ATUAIS ---\n" NORMAL);
		printf("Matricula: %d\n", temp.matricula);
		printf("1 - Nome:  %s\n", temp.nome);
		printf("2 - Idade: %d\n", temp.idade);
		printf("3 - Plano: %s\n", temp.plano);
		printf("4 - Valor: %.2f\n", temp.valor);
		printf("5 - Peso, altura e sexo\n");
		printf("6 - Alterar todos os campos\n");
		printf("0 - Finalizar / Voltar\n");

		opcao = ler_inteiro("O que deseja alterar? ", 0, 6);

		switch (opcao) {
		case 1:
			ler_texto("Novo nome (0 para cancelar): ", temp.nome, TAM_NOME);
			if (strcmp(temp.nome, "0") == 0) {
				strcpy(temp.nome, t->v[i].nome);
				printf(VERMELHO "Alteracao de nome cancelada.\n" NORMAL);
			} else {
				alterou = 1;
			}
			break;

		case 2: {
			int nova_idade = ler_inteiro("Nova idade (0 para cancelar): ", 0, 150);
			if (nova_idade == 0) {
				printf(VERMELHO "Alteracao de idade cancelada.\n" NORMAL);
			} else {
				temp.idade = nova_idade;
				alterou = 1;
			}
			break;
		}

		case 3: {
			char novo_plano[TAM_PLANO];
			do {
				ler_texto("Novo plano (mensal, trimestral ou anual | 0 para cancelar): ", novo_plano, TAM_PLANO);
				if (strcmp(novo_plano, "0") == 0) {
					printf(VERMELHO "Alteracao de plano cancelada.\n" NORMAL);
					break;
				}
				if (!eh_plano_valido(novo_plano)) {
					printf(VERDE "Plano invalido\n" NORMAL);
				}
			} while (!eh_plano_valido(novo_plano));

			if (strcmp(novo_plano, "0") != 0) {
				strcpy(temp.plano, novo_plano);
				alterou = 1;
			}
			break;
		}

		case 4: {
			double novo_valor = ler_real("Novo valor (-1 para cancelar): ", -1);
			if (novo_valor < 0) {
				printf(VERMELHO "Alteracao de valor cancelada.\n" NORMAL);
			} else {
				temp.valor = novo_valor;
				alterou = 1;
			}
			break;
		}

		case 5: {
    			Aluno copia = temp;
    			if (ler_fisico(&copia)) {
        		temp = copia;
			alterou = 1;
			} else {
				printf(VERMELHO "Alteracao de dados fisicos cancelada.\n" NORMAL);
			}

			break;


		case 6: {
			Aluno backup = temp;

			ler_texto("Novo nome (0 para cancelar): ", temp.nome, TAM_NOME);
			if (strcmp(temp.nome, "0") == 0) {
				temp = backup;
				printf(VERMELHO "Alteracao cancelada.\n" NORMAL);
				break;
			}

			temp.idade = ler_inteiro("Nova idade: ", 0, 150);
			if (temp.idade == 0) {
				temp = backup;
				printf(VERMELHO "Alteracao cancelada.\n" NORMAL);
				break;
			}

			do {
				ler_texto("Novo plano (mensal, trimestral ou anual): ", temp.plano, TAM_PLANO);
				if (strcmp(temp.plano, "0") == 0) {
					break;
				}
				if (!eh_plano_valido(temp.plano)) {
					printf(VERDE "Plano invalido\n" VERMELHO);
				}
			} while (!eh_plano_valido(temp.plano));

			if (strcmp(temp.plano, "0") == 0) {
				temp = backup;
				printf(VERMELHO "Alteracao cancelada.\n" NORMAL);
				break;
			}

			temp.valor = ler_real("Novo valor: ", -1);
			if (temp.valor < 0) {
				temp = backup;
				printf(VERMELHO "Alteracao cancelada.\n" VERDE);
				break;
			}

			alterou = 1;
			break;
		}

}

		case 0:
			break;
		}

	} while (opcao != 0);

	if (alterou) {
		t->v[i] = temp;
		return 1;
	}

	return 0;
	}
	

int excluir(Turma *t, int matricula){
	int i = buscar(t, matricula);
	if(i == -1){
		return 0;
	}
	for(int k= i; k < t -> n - 1; k++){
		t -> v[k] = t -> v[k +1];
	}
	t -> n--;
	return 1;
}

static int planos_iguais(const char *a, const char *b) {
    for (int i = 0; ; i++) {
        char c1 = a[i];
        char c2 = b[i];

        if (c1 >= 'A' && c1 <= 'Z') c1 += 32;
        if (c2 >= 'A' && c2 <= 'Z') c2 += 32;

        if (c1 != c2) {
            return 0;
        }
        if (c1 == '\0') {
            return 1;
        }
    }
}

double total_plano(const Turma *t, const char *plano){
	double total = 0;
	for(int i = 0; i < t-> n; i++){
		if(planos_iguais(t -> v[i].plano, plano)){
			total += t -> v[i].valor;
		}
	}
	return total;
}

void consultar_plano(const Turma *t, const char *plano){
	int achou = 0;

	printf(CIANO "\n--- ALUNOS NO PLANO %s ---\n" NORMAL, plano);
	for(int i = 0; i < t -> n; i++){
		if(planos_iguais(t -> v[i].plano, plano)){
			printf("%-6d %-30s %-5d %-12s %10.2f\n",
					t ->v[i].matricula, t -> v[i].nome, t ->v[i].idade,
				       	t ->v[i].plano, t ->v[i].valor);
			achou = 1;
		}
	}
	if(!achou){
		printf(VERMELHO "Nenhum aluno neste plano\n" NORMAL);
	}
	printf("Total: %.2f\n", total_plano(t, plano));
}

void resumo_financeiro(const Turma *t) {
	const char *planos[] = {"mensal", "trimestral", "anual"};
	double geral = 0;

	printf(CIANO "\n===== RESUMO FINANCEIRO =====\n\n" NORMAL);

	printf("Total de alunos: " VERDE "%d\n\n" NORMAL, t->n);
	printf(AMARELO "%-12s %6s %12s\n" NORMAL, "Plano", "Alunos", "Valor");

	for (int p = 0; p < 3; p++) {
		int qtd = 0;
		for (int i = 0; i < t->n; i++) {
			if (strcmp(t->v[i].plano, planos[p]) == 0) {
				qtd++;
			}
		}

		double total = total_plano(t, planos[p]);
		geral += total;

		printf("%-12s %6d " VERDE "%12.2f\n" NORMAL, planos[p], qtd, total);
		}

	printf("\n" VERDE "Total geral: R$ %.2f\n" NORMAL, geral);
}

void ordenar(Turma *t, int ordem) {
	for (int i = 0; i < t->n - 1; i++) {
		for (int j = i + 1; j < t->n; j++) {
			int trocar;

			if(ordem == 1) {
				trocar = t -> v[i].matricula > t -> v[j].matricula;
			} else if (ordem == 2) {
				trocar = strcmp(t -> v[i].nome, t -> v[j].nome) > 0;
			} else if(ordem == 3){
				trocar = t -> v[i].idade > t->v[j].idade;
			} else if (ordem == 4) {
				trocar = t->v[i].valor < t->v[j].valor;
			}

			if (trocar) {
				Aluno aux = t->v[i];
				t -> v[i] = t->v[j];
				t-> v[j] = aux;
			}
		}
	}
}

void recomendar_treino(const Turma *t, int matricula) {
    int i = buscar(t, matricula);
    if (i == -1) {
        printf(VERDE "Aluno nao encontrado.\n" NORMAL);
        return;
    }
    Aluno a = t->v[i];
    if (a.peso <= 0 || a.altura <= 0) {
        printf("Cadastre peso e altura primeiro.\n");
        return;
    }
    double imc = a.peso / (a.altura * a.altura);

    printf("\n%s | %d anos | %c | %.1f kg | IMC %.1f\n", a.nome, a.idade, a.sexo, a.peso, imc);
    if (imc < 18.5) {
        printf("Sugestao: ganho de massa muscular\n");
    }else if (imc < 25) {
        printf("Sugestao: condicionamento e forca\n");
    }else if (imc < 30) {
        printf("Sugestao: emagrecimento (musculacao e aerobico)\n");
    }else {
        printf("Sugestao: emagrecimento com baixo impacto\n");
    }
    if(a.sexo == 'F') {
        printf("Dica: forca ajuda na saude dos ossos\n");
    }else {
        printf("Dica: incluir alongamento e mobilidade\n");
    }
    printf("O instrutor deve avaliar antes de aplicar.\n");
}
