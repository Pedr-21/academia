#include <stdio.h>
#include <ctype.h>
#include "validacao.h"
#include "aluno.h"
#include "arquivo.h"

#define CIANO "\033[36m"
#define VERDE "\033[32m"
#define VERMELHO "\033[31m"
#define NORMAL "\033[0m"
#define AMARELO "\033[33m"

static void pausar(void) {
	int c;
	printf(AMARELO "\nPressione Enter para continuar..." NORMAL);
	while ((c = getchar()) != '\n' && c != EOF);
}

static void salvar_dados(const Turma *t){
	if(!gravar(ARQUIVO_ALUNOS, t)){
		printf(VERMELHO "Aviso: erro ao salvar os dados no arquivo.\n" NORMAL);
	}
}

static int confirmar(const char *mensagem){
	char resp[10];
	ler_texto(mensagem, resp, sizeof(resp));
	return (toupper((unsigned char)resp[0]) == 'S');
}

int main(void) {
	Turma t;
	inicializar(&t);
	carregar(ARQUIVO_ALUNOS, &t);
	int opcao;
	int matricula, i;
	int criterio;
	
        printf(CIANO "\n================================\n");
	printf("      SISTEMA DA ACADEMIA\n");
	printf("  Controle de alunos e planos\n");
	printf("================================\n" NORMAL);
	pausar();

	do {
		printf(CIANO "\n============= MENU =============\n" NORMAL);
		printf(VERDE " CADASTRO\n" NORMAL);
		printf("1 - Cadastrar aluno\n");
	        printf("2 - Alterar dados\n");
         	printf("3 - Excluir aluno\n");
		printf(VERDE " CONSULTAS\n" NORMAL);
        	printf("4 - Listar alunos\n");
	        printf("5 - Buscar por matricula\n");
	        printf("6 - Consultar plano\n");
		printf("7 - Resumo financeiro\n");
		printf("8 - Recomendar treino\n");
		printf(AMARELO "\n0 - Salvar e sair\n" NORMAL);
		printf(CIANO "===================================\n" NORMAL);
          	opcao = ler_inteiro("Opcao: ", 0, 8);
		
		switch (opcao) {
		case 1:
			printf(CIANO "\n======= CADASTRAR ALUNO =======\n" NORMAL);
			
			if (cadastrar(&t)) {
				printf(VERDE "Aluno cadastrado com sucesso!\n" NORMAL);
			} else {
				printf(VERMELHO "Nao foi possivel cadastrar o aluno.\n" NORMAL);
			}
			
			break;

		case 2:
			printf(CIANO "\n======= ALTERAR ALUNO =======\n" NORMAL);

			matricula = ler_inteiro("Matricula: ", 1, 999999);
			
			if(matricula == 0) {
				printf(AMARELO "Nenhuma alteracao realizada.\n" NORMAL);
			}

			if (alterar(&t, matricula)) {
				printf(VERDE "Dados alterados com sucesso!\n" NORMAL);
			} else {
				printf(VERMELHO "Alteracao cancelada.\n" NORMAL);
			}
			
			break;

		case 3:
			printf(CIANO "\n======= EXCLUIR ALUNO =======\n" NORMAL);
			matricula = ler_inteiro("Matricula: ", 1, 999999);
			i=buscar(&t, matricula);
			
			if(i==-1){
				printf(VERMELHO "Aluno nao encontrado.\n" NORMAL);
			
			}else{
				printf(VERDE "Aluno encontrado!\n" NORMAL "Nome: %s\nPlano: %s\nValor: %.2f\n", 
						t.v[i].nome, t.v[i].plano, t.v[i].valor);

			if(confirmar("Tem certeza que deseja excluir esse aluno? (S/N): " )){

			if (excluir(&t, matricula)) {
				salvar_dados(&t);
				printf(VERDE "Aluno excluido com sucesso!\n" NORMAL);
			} 
			
			else {
				printf(VERMELHO "Erro ao excluir o aluno.\n" NORMAL);
			} 

			}
			else {
				printf(AMARELO "Exlusao cancelada.\n" NORMAL);
			}
			}

			break;

		case 4:
			printf(CIANO "\n======= LISTA DE ALUNOS =======\n" NORMAL);

			printf("1 - Matricula\n2 - Nome\n3 - Idade\n4 - Valor\n");
			criterio = ler_inteiro("Ordenar por: ", 1, 4);

			ordenar(&t, criterio);
			listar(&t);

			break;

		case 5: {
				int repetir;
            			do {
					printf(CIANO "\n======= BUSCAR ALUNO =======\n" NORMAL);
                			matricula = ler_inteiro("Matricula (0 para voltar ao menu): ", 0, 999999);
                			if (matricula == 0) {
                    				break;
					}

                		i = buscar(&t, matricula);
                		if (i == -1) {
                    			printf(VERMELHO "Aluno nao encontrado.\n" NORMAL);
                		} else {
					printf(VERDE "\n======= ALUNO ENCONTRADO =======\n" NORMAL);
                    			printf("Matricula: %d\n", t.v[i].matricula);
                    			printf("Nome:      %s\n", t.v[i].nome);
                   			printf("Idade:     %d anos\n", t.v[i].idade);
                    			printf("Plano:     %s\n", t.v[i].plano);
                   			printf("Valor:     R$ %.2f\n", t.v[i].valor);
                    			printf("Peso:      %.1f kg\n", t.v[i].peso);
                    			printf("Altura:    %.2f m\n", t.v[i].altura);
                    			printf("Sexo:      %c\n", t.v[i].sexo);
                		}

                		printf("\n1 - Buscar outro aluno\n");
                		printf("0 - Voltar ao menu\n");
                		repetir = ler_inteiro("Opcao: ", 0, 1);
				} while (repetir == 1);
            			break;
        }
		case 6: {
				int opcao_plano;
				
            			do {
                			printf(CIANO "\n======= CONSULTAR PLANO =======\n" NORMAL);
                			printf("1 - Mensal\n");
                			printf("2 - Trimestral\n");
                			printf("3 - Anual\n");
                			printf("0 - Voltar ao menu\n");

				        opcao_plano = ler_inteiro("Escolha o plano: ", 0, 3);

                			if (opcao_plano == 1) {
                    				consultar_plano(&t, "mensal");
                			} else if (opcao_plano == 2) {
                			        consultar_plano(&t, "trimestral");
                			} else if (opcao_plano == 3) {
                    				consultar_plano(&t, "anual");
                			}

            			} while (opcao_plano != 0);
				
				break;
        }
		case 7:
			resumo_financeiro(&t);
			break;

		case 8:
			printf(CIANO "\n======= RECOMENDAR TREINO =======\n" NORMAL);

			matricula = ler_inteiro("Matricula (0 para cancelar): ", 0, 999999);
			if (matricula == 0) {
				printf(AMARELO "Operacao cancelada.\n" NORMAL);
				break;
			}

			recomendar_treino(&t, matricula);

			break;

		case 0:

			break;

		default:
			printf(VERMELHO "Opcao invalida.\n" NORMAL);
		}
		
		if (opcao != 0) {
			pausar();
		}
	
	} while(opcao != 0);

	if (!gravar(ARQUIVO_ALUNOS, &t)) {
		printf(VERMELHO "Erro ao gravar os dados.\n" NORMAL);
		liberar(&t);
		return 1;
	}

	liberar(&t);
	printf(VERDE "Dados salvos. Ate logo!\n" NORMAL);
	return 0;
}

