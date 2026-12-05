#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <arbol.h>
#include <Nodo.h>

int *crearEntero(int num);
int compararEntero(void *a,void *b);
void imprimir(void *dato);

int main(void)
{
	Arbol arbol = inicializarArbol(compararEntero);
	int opcion = 0;
	int valor;
	int *encontrado;

	do
	{
		printf("\nOpciones\n");
		printf("1. Insertar\n");
		printf("2. Mostrar\n");
		printf("3. Flip\n");
		printf("4. Buscar\n");
		printf("5. Cerrar\n");
		inputEntero("Seleccione una opcion:", &opcion);

		switch(opcion)
		{
			case 1:
				inputEntero("Numero: ", &valor);
				insertarArbolO(&arbol,crearEntero(valor));
				break;

			case 2:
				if(!arbol.raiz)
				{
					printf("Vacio\n");
					break;
				}
				printf("\nArbol\n");
				imprimirArbol(arbol,imprimir);
				printf("\n\nOrden:");
				imprimirOrden(arbol,imprimir,ORDEN);
				printf("\n");
				break;

			case 3:
				flipArbol(&arbol);
				printf("Arbol volteado\n");
				break;

			case 4:
				inputEntero("Numero: ", &valor);
				// buscarArbol regresa el dato si lo encuentra o NULL si no
				encontrado = buscarArbol(&arbol,&valor);
				if(encontrado)
					printf("Encontrado: %d\n",*encontrado);
				else
					printf("No existe\n");
				break;

			case 5:
				eliminarArbol(&arbol,free);
				printf("Fin\n");
				break;

			default:
				printf("Opcion invalida\n");
		}
	}while(opcion != 5);

	return 0;
}

int *crearEntero(int num)
{
	int *dato = malloc(sizeof(int));
	*dato = num;
	return dato;
}

// regresa negativo si a<b  0 si son iguales, + a>b
int compararEntero(void *a,void *b)
{
	return *(int*)a - *(int*)b;
}

void imprimir(void *dato)
{
	printf("%d",*(int*)dato);
}
