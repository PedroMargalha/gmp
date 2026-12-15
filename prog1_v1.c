#include <stdio.h>
#include <gmp.h>

int main(int argc, char* argv[])
{
	mpz_t num1, num2, result; // Declaração
				  
	mpz_init(num1); // Inicialização
	mpz_init(num2);
	mpz_init(result);

	gmp_printf("\n\"Multiplicação de 2 inteiros de qualquer dimensão\"\n");

	gmp_printf("Primeiro número: ");
	gmp_scanf("%Zd", num1);

	gmp_printf("Segundo número: ");
	gmp_scanf("%Zd", num2);
	
	mpz_mul(result,num1,num2);
	gmp_printf("O Resultado = %Zd", result);

	mpz_clear(num1); // Finalização
	mpz_clear(num2);
	mpz_clear(result);

	return 0;
}
