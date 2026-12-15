#include <stdio.h>
#include <stdlib.h>
#include <gmp.h>
#include <time.h>
#include <math.h>

#include "constantes.h"

int main(int argc, char* argv[]){
	int i;	
	char opcao;
	char input_str[MAX_SIZE];
	clock_t inicio, fim;
	double tempo_execucao;

	double base_double, resultado_double;

	mpz_t base, modulo, infinito, exp, resultado;
	
	mpz_init(base);
	mpz_init(modulo);
	mpz_init(infinito);
	mpz_init(exp);
	mpz_init(resultado);

	mpz_set_str(infinito, REAL_BIG_NUMBER, 10);
	
	do{
	printf("\n====================================\n");
        printf("       CALCULADORA - POTENCIAS\n");
        printf("====================================\n");
        printf("1 - Calcular exponenciacao GMP.h\n");
	printf("2 - Calcular exponenciacao modular GMP.h\n");
	printf("3 - Calcular exponenciaçao mod infinito GMP.h\n");
	printf("4 - Calcular exponenciação com MATH.h\n");
	printf("5 - Exponenciação inteira por laço\n");
        printf("x - Sair\n");
        printf("====================================\n");
        printf("Escolha uma opcao: ");	

	for(i=0; i < MAX_SIZE; i++)
		input_str[i]='\0';

	fgets(input_str, sizeof(input_str), stdin);
	opcao = input_str[0];

	switch (opcao){
		case '1':
			printf("Introduza a Base: ");
			fgets(input_str, sizeof(input_str), stdin);
			if (mpz_set_str(base, input_str, 10)!=0){
				printf("Número inválido!\n");
				break;
			}
			//Calcular a exponenciacao
			inicio = clock();
			mpz_pow_ui(resultado, base, EXPOENTE);
			fim = clock();

			tempo_execucao = (double)(fim-inicio) / CLOCKS_PER_SEC;
			
			printf("\nResultado da exponenciacao:\n");
			gmp_printf("%Zd ^ %d = %Zd\n",
					base,EXPOENTE,resultado);
			printf("Tempo de execução: %.8f segundos\n", tempo_execucao);
			break;
		case '2':
			printf("Introduza a Base: ");
			fgets(input_str, sizeof(input_str), stdin);
			if (mpz_set_str(base, input_str, 10)!=0){
				printf("Número inválido!\n");
				break;
			}

			printf("Introduza o Módulo: ");
			fgets(input_str, sizeof(input_str), stdin);
			if(mpz_set_str(modulo, input_str, 10)!=0){
				printf("Numero inválido!\n");
				break;			
			}
			if(mpz_sgn(modulo) < 0){
				printf("Erro: o módulo deve ser um inteiro não negativo.\n");
				break;
			}
			
			//Calcular a exponenciacao
		        	
			inicio = clock();
			mpz_powm_ui(resultado, base, EXPOENTE, modulo);
			fim = clock();
			tempo_execucao = (double)(fim-inicio) /  CLOCKS_PER_SEC;


			gmp_printf("\nResultado da exponenciacao de modulo %Zd \n", modulo);
			gmp_printf("(%Zd ^ %d)mod %Zd = %Zd\n",
					base,EXPOENTE,modulo, resultado);

			printf("Tempo de execução: %8f segundos\n", tempo_execucao);
			break;
		case '3':
			
			printf("Introduza a Base: ");
			fgets(input_str, sizeof(input_str), stdin);
			if (mpz_set_str(base, input_str, 10)!=0){
				printf("Número inválido!\n");
				break;
			}
			mpz_set_str(exp, EXPOENTE_STR, 10);

			//Calcular a exponenciação
			inicio = clock();
			mpz_powm(resultado, base, exp, infinito);
			fim = clock(); 

			tempo_execucao = (double)(fim-inicio) / CLOCKS_PER_SEC;
			
			gmp_printf("%Zd ^ 2 = %Zd\n",
					base,resultado);
			printf("Tempo de execução: %.8f segundos\n", tempo_execucao);

			break;
		case '4':
			printf("Introduza a Base: ");
			fgets(input_str, sizeof(input_str), stdin);
			if (mpz_set_str(base, input_str, 10)!=0){
				printf("Número inválido!\n");
				break;
			}
			base_double = mpz_get_d(base);

			//Calcular a exponenciacao
			inicio = clock();
			resultado_double = pow(base_double, EXPOENTE);
			fim = clock();

			tempo_execucao = (double)(fim-inicio) / CLOCKS_PER_SEC;
			
			printf("%.f ^ 2 = %f\n",
					base_double,resultado_double);
			printf("Tempo de execução: %.8f segundos\n", tempo_execucao);
			break;
		case '5':
			printf("Introduza a Base: ");
			fgets(input_str, sizeof(input_str), stdin);
			if (mpz_set_str(base, input_str, 10)!=0){
				printf("Número inválido!\n");
				break;
			}
			base_double = mpz_get_d(base);
			
			inicio = clock();
			resultado_double = 1;
			for(unsigned int i = 0; i < EXPOENTE; i++){
				resultado_double *= base_double;
			}
			fim = clock();

			tempo_execucao = (double)(fim-inicio) / CLOCKS_PER_SEC;
			
			printf("%.f ^ 2 = %f\n",
					base_double,resultado_double);
			printf("Tempo de execução: %.8f segundos\n", tempo_execucao);
			break;

		case 'x':
			printf("\nGoodbye\n");
			break;
	
		default:
			printf("\nOpção inválida! Tente novamente.\n");
			break;
	
		}
	}while(opcao != 'x');
	
	mpz_clear(base);
	mpz_clear(modulo);
	mpz_clear(resultado);

	return 0;
}
