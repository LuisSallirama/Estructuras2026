#ifndef HEAP_H
#define HEAP_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>
#include <Pila.h>
#include <arbol.h>

typedef enum
{
	HEAPMIN = -1,
	HEAPMAX = 1
}HeapType;

typedef struct
{
	void **datos;
	size_t cant;
	HeapType type;
	fn_comparar comparar;
}Heap;

void insertarHeap(Heap*,void*);
void* removerHeap(Heap*);
void imprimirHeap(Heap*,fn_imprimir);

void intercambios(Heap*,Pila,int*);
void heapify_up(Heap *);
void heapify_down(Heap *);

void* eliminarPosHeap(Heap*,size_t);
void vaciarHeap(Heap*,fn_free);
Arbol heapAArbol(Heap*);
#endif
