#ifndef ARBOL_H
#define ARBOL_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>
#include <Pila.h>


#define PREORDEN 1
#define ORDEN 2
#define POSTORDEN 3
#define INVERSO 4
#define IZQUIERDA 0
#define DERECHA 1

typedef void* (*fn_copiar)(void*);

typedef struct
{
	Nodoa *raiz;
	size_t cant;
	Orden orden;
	fn_comparar comparar;
}Arbol;

size_t altura(Arbol);
size_t alturaI(Arbol);
void imprimirOrden(Arbol arbol,fn_imprimir,int opcion);
void imprimirArbol(Arbol arbol,fn_imprimir imprimir);

//PRACTICA 5
Arbol inicializarArbol(fn_comparar comparar);
void insertarArbolO(Arbol *arbol,void *dato);
void* buscarArbol(Arbol *arbol,void *dato);
void flipArbol(Arbol *arbol);
int eliminarDatoArbol(Arbol *arbol,void *dato,fn_free liberar);
int factorEquilibrio(Nodoa *nodo);
int arbolBalanceado(Arbol arbol);
Arbol equilibrarArbol(Arbol arbol,fn_copiar copiar);
void eliminarArbol(Arbol *arbol,fn_free liberar);

#endif
