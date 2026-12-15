#include <stdio.h>
#include <gmp.h>

#define MAX_BUFFER 1000

int main(int argc, char* argv[])
{
	mpz_t num1, num2, result; // Declaração
	
	int i;
	char input_str[MAX_BUFFER];	

	mpz_init(num1); // Inicialização
	mpz_init(num2);
	mpz_init(result);

	for(i=0;i<MAX_BUFFER;i++)
		input_str[i]='\0';

	gmp_printf("\n\"Multiplicação de 2 inteiros de qualquer dimensão (versão 2)\"\n");

	gmp_printf("Primeiro número: ");
	fgets(input_str, sizeof(input_str), stdin);
	mpz_set_str(num1, input_str, 10);


	gmp_printf("Segundo número: ");
	fgets(input_str, sizeof(input_str), stdin);
	mpz_set_str(num2, input_str, 10);
	
	mpz_mul(result,num1,num2);
	gmp_printf("O Resultado = %Zd", result);

	mpz_clear(num1); // Finalização
	mpz_clear(num2);
	mpz_clear(result);

	return 0;
}
