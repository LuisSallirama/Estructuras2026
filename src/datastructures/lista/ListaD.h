#ifndef LISTAD_H
#define LISTAD_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>

typedef struct
{	
	Nodod *inicio;
	Nodod *fin;
	Nodod *actual;     
	size_t cant;
	Orden orden;
	int circular;        // bandera bucle
	fn_comparar comparar;	
}ListaD;

ListaD inicializarListaD(void);
void insertarOrdenadoD(ListaD *lista,void *dato);
void imprimirListaIFD(ListaD lista,fn_imprimir imprimir);
void imprimirListaFID(ListaD lista,fn_imprimir imprimir);
void eliminarListaD(ListaD *lista,fn_free liberar);
void eliminarDatoD(ListaD *lista,void *dato,fn_comparar comparar);
void insertarInicioD(ListaD *lista,void *dato);
void insertarFinalD(ListaD *lista,void *dato);
void insertarEnPosicionD(ListaD *lista,void *dato,int pos);
void eliminarPosicionD(ListaD *lista,fn_free liberar,int pos);
int buscarDatoD(ListaD lista,void *dato,fn_comparar comparar);
void ordenarListaD(ListaD *lista,fn_comparar comparar,Orden orden);

void toggleCircularD(ListaD *lista);
void avanzarActualD(ListaD *lista);
void retrocederActualD(ListaD *lista);
void reiniciarActualD(ListaD *lista);

#endif