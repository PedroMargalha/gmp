#include <stdio.h>
#include <gmp.h>
#include <time.h>

#include "constantes.h"

int main(int argc, char* argv[]){
	int i;
	char opcao;
	char input_str[MAX_SIZE];
	double cpuTime;
	clock_t start, end;

	mpz_t base, expoente, modulo, infinito, resultado;
	
	mpz_init(base);
	mpz_init(expoente);
	mpz_init(modulo);
	mpz_init(infinito);
	mpz_init(resultado);
	
	mpz_set_str(infinito, REAL_BIG_NUMBER,10);

	do{
	printf("\n====================================\n");
        printf("       CALCULADORA GMP - POTENCIAS\n");
        printf("====================================\n");
        printf("1 - Calcular exponenciacao\n");
	printf("2 - Calcular exponenciacao modular\n");
	printf("3 - Calcular exponenciacao modular, módulo infinito\n");
        printf("x - Prima x para sair\n");
        printf("====================================\n");
        printf("Escolha uma opcao: ");

	for(i=0; i<MAX_SIZE;i++)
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

			printf("Introduza o Expoente: ");
			fgets(input_str, sizeof(input_str), stdin);
			if(mpz_set_str(expoente, input_str, 10)!=0){
				printf("Numero inválido!\n");
				break;			
			}
			if(mpz_sgn(expoente) < 0){
				printf("Erro: o expoente deve ser um inteiro não negativo.\n");
				break;
			}

			start = clock();	
			//Calcular a exponenciacao
			mpz_pow_ui(resultado, base, mpz_get_ui(expoente));
			end = clock();
	
			printf("\nResultado da exponenciacao:\n");
			gmp_printf("%Zd ^ %Zd = %Zd\n",
					base,expoente,resultado);

			cpuTime = (double)(end-start)/CLOCKS_PER_SEC;
			printf("Levei %f segundos a calcular.\n", cpuTime);


			break;
		case '2':
			printf("Introduza a Base: ");
			fgets(input_str, sizeof(input_str), stdin);
			if (mpz_set_str(base, input_str, 10)!=0){
				printf("Número inválido!\n");
				break;
			}

			printf("Introduza o Expoente: ");
			fgets(input_str, sizeof(input_str), stdin);
			if(mpz_set_str(expoente, input_str, 10)!=0){
				printf("Numero inválido!\n");
				break;			
			}
			if(mpz_sgn(expoente) < 0){
				printf("Erro: o expoente deve ser um inteiro não negativo.\n");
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
			
			start = clock();
			//Calcular a exponenciacao
			mpz_powm(resultado, base, expoente, modulo);
			end = clock();
			
			gmp_printf("\nResultado da exponenciacao de modulo %Zd \n", modulo);
			gmp_printf("(%Zd ^ %Zd)mod %Zd = %Zd\n",
					base,expoente,modulo, resultado);

			cpuTime = (double)(end-start)/CLOCKS_PER_SEC;
			printf("Levei %f segundos a calcular.\n", cpuTime);

			break;
		case '3':
			printf("Introduza a Base: ");
			fgets(input_str, sizeof(input_str), stdin);
			if (mpz_set_str(base, input_str, 10)!=0){
				printf("Número inválido!\n");
				break;
			}

			printf("Introduza o Expoente: ");
			fgets(input_str, sizeof(input_str), stdin);
			if(mpz_set_str(expoente, input_str, 10)!=0){
				printf("Numero inválido!\n");
				break;			
			}
			if(mpz_sgn(expoente) < 0){
				printf("Erro: o expoente deve ser um inteiro não negativo.\n");
				break;
			}
			//Calcular a exponenciacao
			start = clock();
			mpz_powm(resultado, base, expoente, infinito);
			end = clock();

			printf("\nResultado da exponenciacao:\n");
			gmp_printf("%Zd ^ %Zd = %Zd\n",
					base,expoente,resultado);

			cpuTime = (double)(end-start)/CLOCKS_PER_SEC;
			printf("Levei %f segundos a calcular.\n", cpuTime);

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
	mpz_clear(expoente);
	mpz_clear(modulo);
	mpz_clear(infinito);
	mpz_clear(resultado);

	return 0;
}
