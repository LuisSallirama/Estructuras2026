#include "alumno.h"

Alumno *crearAlumno(unsigned int matricula)
{
	Alumno *nuevo = calloc(1, sizeof(Alumno));
	if (!nuevo) return NULL;
	nuevo->matricula = matricula;
	inputCadena("Captura nombre: ", nuevo->nombre, MAX);
	inputEntero("Captura semestres: ", &nuevo->semestres);
	inputFloat("Captura promedio: ", &nuevo->promedio);
	return nuevo;
}

void imprimirAlumno(void *a)
{	
	if (!a) return;
	Alumno *alumno = (Alumno*)a;
	printf("%-10u | %-20s | %-3d | %.2f", alumno->matricula, alumno->nombre, alumno->semestres, alumno->promedio);
}

int compararMatricula(void *a, void *b)
{ 
	Alumno *al1 = (Alumno*)a; 
	Alumno *al2 = (Alumno*)b; 
	if (al1->matricula < al2->matricula) return -1;
	if (al1->matricula > al2->matricula) return 1;
	return 0;
}

int compararNombre(void *a, void *b)
{
	Alumno *al1 = (Alumno*)a; 
	Alumno *al2 = (Alumno*)b;
	return strcmpIC(al1->nombre, al2->nombre);
}

int compararSemestre(void *a, void *b)
{
	Alumno *al1 = (Alumno*)a;
	Alumno *al2 = (Alumno*)b;	
	return al1->semestres - al2->semestres;
}

int compararPromedio(void *a, void *b)
{
	Alumno *al1 = (Alumno*)a;
	Alumno *al2 = (Alumno*)b;
	if (al1->promedio < al2->promedio) return -1;
	if (al1->promedio > al2->promedio) return 1;
	return 0;
}