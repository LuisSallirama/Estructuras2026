#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include "calculadora.h"

int main(void)
{
	char infix[MAX_EXP] = "";
	char postfix[MAX_EXP] = "";
	double valores[128];             // indice
	Arbol arbol = inicializarArbol(NULL);
	int opcion = 0;

	do
	{
		printf("\nExpresion: %s\n",infix);
		printf("1. capturar expresion\n");
		printf("2. imprimir arbol de expresion\n");
		printf("3. evaluar expresion\n");
		printf("4.terminar programa\n");
		if(!inputEntero("Opcion: ", &opcion))
			opcion = -1;

		switch(opcion)
		{
			case 1:
			{
				char nueva[MAX_EXP];
				inputCadena("Expresion: ",nueva,MAX_EXP);
				if(!validarExpresion(nueva))
				{
					printf("Operacion incompleta. Revisar y volver a enviar\n");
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

			case 2:
				if(!arbol.raiz)
				{
					printf("Primero captura una expresion\n");
					break;
				}
				printf("\nArbol\n");
				imprimirArbol(arbol,imprimirCaracter);
				printf("\n\nPostfix: %s\n",postfix);
				break;

			case 3:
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

			case 4:
				eliminarArbol(&arbol,free);
				printf("Fin\n");
				break;

			default:
				printf("Opcion invalida\n");
		}
	}while(opcion != 4);

	return 0;
}
