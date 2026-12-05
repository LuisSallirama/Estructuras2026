#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <arbol.h>
#include <Nodo.h>

int *crearEntero(int);
void* copiarEntero(void*);
int compararEntero(void*,void*);
void imprimir(void*);
void mostrarArbol(char *nombre,Arbol arbol);

int main(void)
{
	Arbol arbolA = inicializarArbol(compararEntero);
	Arbol arbolB = inicializarArbol(compararEntero);
	int opcion = 0;
	int valor;

	do
	{
		printf("\nOpciones\n");
		printf("1. Insertar\n");
		printf("2. Eliminar\n");
		printf("3. Equilibrar\n");
		printf("4. Mostrar\n");
		printf("5. Cerrar\n");
		inputEntero("Seleccione una opcion:", &opcion);

		switch(opcion)
		{
			case 1:
				inputEntero("Numero: ", &valor);
				if(buscarArbol(&arbolA, &valor))
					printf("Ya existe\n");
				else
					insertarArbolO(&arbolA,crearEntero(valor));
				break;
			case 2:
				inputEntero("Numero: ", &valor);
				if(eliminarDatoArbol(&arbolA,&valor,free))
					printf("Eliminado\n");
				else
					printf("No existe\n");
				break;
			case 3:
				eliminarArbol(&arbolB,free);
				arbolB = equilibrarArbol(arbolA,copiarEntero);
				printf("Arbol equilibrado\n");
				break;
			case 4:
				mostrarArbol("A",arbolA);
				mostrarArbol("B",arbolB);
				break;
			case 5:
				eliminarArbol(&arbolA,free);
				eliminarArbol(&arbolB,free);
				printf("Fin\n");
				break;
			default:
				printf("Opcion invalida\n");
		}
	}while(opcion != 5);

	return 0;
}

void mostrarArbol(char *nombre,Arbol arbol)
{
	printf("\nArbol %s\n",nombre);
	if(!arbol.raiz)
	{
		printf("Vacio\n");
		return;
	}
	imprimirArbol(arbol,imprimir);
	printf("\n\nOrden:");
	imprimirOrden(arbol,imprimir,ORDEN);
	printf("\nAltura: %d\n",(int)altura(arbol));
	printf("FE: %d\n",factorEquilibrio(arbol.raiz));
	if(arbolBalanceado(arbol))
		printf("Balanceado\n");
	else
		printf("No balanceado\n");
}

int *crearEntero(int num)
{
	int *dato = calloc(1,sizeof(int));
	*dato = num;
	return dato;
}

void* copiarEntero(void *dato)
{
	return crearEntero(*(int*)dato);
}

int compararEntero(void *a,void *b)
{
	return *(int*)a - *(int*)b;
}

void imprimir(void *dato)
{
	printf("%d",*(int*)dato);
}
