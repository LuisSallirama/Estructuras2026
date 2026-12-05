#ifndef ALUMNO_H
#define ALUMNO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>

#define MAX 64

typedef struct
{
	unsigned int matricula;
	char nombre[MAX];
	int semestres;
	float promedio;
} Alumno;

Alumno *crearAlumno(unsigned int matricula);
void imprimirAlumno(void *a);
int compararMatricula(void *a, void *b);
int compararNombre(void *a, void *b);
int compararSemestre(void *a, void *b);
int compararPromedio(void *a, void *b);

#endif