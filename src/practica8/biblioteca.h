#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <HashQ.h>
#include <arbol.h>
#include "Libro.h"

typedef struct
{
	HashQTable isbn;
	HashQTable titulo;
	HashQTable autor;
	HashQTable fecha;
	HashQTable inicialTitulo;
	HashQTable inicialAutor;
}Motor;

void crearMotor(Motor *motor);
void buscarIsbn(Motor *motor,char *isbn);
void buscarTitulo(Motor *motor,char *titulo);
void buscarRangoTitulo(Motor *motor,char ini,char fin);
void buscarAutor(Motor *motor,char *autor);
void buscarRangoAutor(Motor *motor,char ini,char fin);
void buscarFecha(Motor *motor,int fecha);
void buscarRangoFecha(Motor *motor,int ini,int fin);
void mostrarLibros(Motor *motor);
int eliminarLibro(Motor *motor,char *isbn);
void liberarMotor(Motor *motor);
char mayus(char c);

#endif
