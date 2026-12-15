#include <stdio.h>
#include <gmp.h>

#define MAX_BUFFER 1000

int main(int argc, char* argv[])
{
	mpz_t num; // Declaração			   
	int i;

	char input_str[MAX_BUFFER];

	mpz_init(num); // Inicialização
	
	for(i=0;i<MAX_BUFFER;i++)
		input_str[i]='\0';

	gmp_printf("\n\"A testar se um número é primo!!!\"\n");

	gmp_printf("Introduza o número a testar: ");
	fgets(input_str, sizeof(input_str), stdin);
	mpz_set_str(num, input_str, 10);

	/* 40 Miller-Robin reps (reasonable range is 15 to 50) */
	i=0;
	while(i<15 || i>50){
		printf("Introduza o nível de precisão (15-50): ");
		scanf("%d", &i);
		if(i<15 || i>50)
			printf("O nível de precisão inserido não está correto.\nIntroduza um número inteiro entre 15 e 50\n");
	}
	printf("%d",i);
	i = mpz_probab_prime_p(num, i);

	if(i == 2){
		gmp_printf("%Zd é definitivamente um número primo.\n", num);
	}else if(i == 1){
		gmp_printf("%Zd é provavelmente um número primo.\n", num);
	}else{
		gmp_printf("%Zd não é definitivamente um número primo.\n", num);
	}
	
	mpz_clear(num); // Finalização

	return 0;
}
