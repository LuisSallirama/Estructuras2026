#ifndef IMPRESORA_H
#define IMPRESORA_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>
#include <heap.h>

typedef struct
{
	char *base;
	int paginas;
}Doc;

Doc* crearDoc(void);
int compararDoc(void*,void*);
void imprimirDoc(void*);
void mostrarPrimeros(Heap *heap);
void mostrarCola(Heap *heap);

#endif
