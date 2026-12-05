#include <stdio.h>
#include <iostring.h>
#include "practica3.h"

int main(void)
{
	char cadena[MAX_CADENA];
	int opcion = 0;

	do
	{
		printf("Opciones\n");
		printf("1. Palindromo\n");
		printf("2. Verificacion de parentesis\n");
		printf("3. Cerrar\n");
		inputEntero("Seleccione una opcion:", &opcion);

		switch (opcion)
		{
			case 1:
				inputCadena("Ingrese la palabra o frase: ", cadena, MAX_CADENA);
				if (esPalindromo(cadena))
					printf("\"%s\" SI es un palindromo.\n", cadena);
				else
					printf("\"%s\" NO es un palindromo.\n", cadena);
				break;

			case 2:
				inputCadena("Ingrese la cadena: ", cadena, MAX_CADENA);
				if (validarParentesis(cadena))
					printf("\"%s\" -> Valido\n", cadena);
				else
					printf("\"%s\" -> Invalido\n", cadena);
				break;

			case 3:
				printf("Finalizando ejecucion...\n");
				break;

			default:
				printf("Opcion invalida, intente de nuevo.\n");
		}
	} while (opcion != 3);

	return 0;
}
