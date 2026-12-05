#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include "expresion.h"

int main(void)
{
	char infix[MAX_EXP] = "";
	char postfix[MAX_EXP] = "";
	double valores[128];             // indice
	Arbol arbol = inicializarArbol(NULL);
	int opcion = 0;

	do
	{
		printf("\nEXPRESION: %s\n\n",infix);
		printf("[0] CAPTURAR EXPRESION\n");
		printf("[1] IMPRIMIR ARBOL DE EXPRESION\n");
		printf("[2] EVALUAR EXPRESION\n");
		printf("[3] TERMINAR PROGRAMA\n");
		if(!inputEntero("Opcion: ", &opcion))
			opcion = -1;

		switch(opcion)
		{
			case 0:
			{
				char nueva[MAX_EXP];
				inputCadena("Expresion: ",nueva,MAX_EXP);
				if(!validarExpresion(nueva))
				{
					printf("Expresion invalida\n");
					break;
				}
				// libero el arbol anterior
				eliminarArbol(&arbol,free);
				strcpy(infix,nueva);
				infixAPostfix(infix,postfix);
				arbol = postfixAArbol(postfix);
				printf("Postfix: %s\n",postfix);
				break;
			}

			case 1:
				if(!arbol.raiz)
				{
					printf("Primero captura una expresion\n");
					break;
				}
				printf("\nArbol\n");
				imprimirArbol(arbol,imprimirCaracter);
				printf("\n\nPostfix: %s\n",postfix);
				break;

			case 2:
				if(!arbol.raiz)
				{
					printf("Primero captura una expresion\n");
					break;
				}
				capturarValores(infix,valores);
				printf("\nResultado = ");
				imprimirConValores(infix,valores);
				printf(" = %g\n",evaluarArbol(arbol.raiz,valores));
				break;

			case 3:
				eliminarArbol(&arbol,free);
				printf("Fin\n");
				break;

			default:
				printf("Opcion invalida\n");
		}
	}while(opcion != 3);

	return 0;
}
