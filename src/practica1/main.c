#include <stdio.h>
#include <stdlib.h>

#include <iostring.h>
#include <Lista.h>
#include "alumno.h"

fn_comparar seleccionarCampo(const char *titulo);
void buscarAlumno(Lista lista);

int main(void)
{
	Lista lista = inicializarLista();
	lista.comparar = compararMatricula;
	lista.orden = ASCENDENTE;

	int opcion = 0;

	do {
		printf("Opciones\n");
		printf("1. Registrar Alumno\n");
		printf("2. Desplegar Alumnos\n");
		printf("3. Reordenar Lista\n");
		printf("4. Buscar Alumno\n");
		printf("5. Borrar Alumno\n");
		printf("6. Cerrar\n");
		inputEntero("Seleccione una opcion:", &opcion);

		switch(opcion) {
			case 1: {
				unsigned int mat = 0;
				if(!inputEnteroSinSigno("\n Captura matricula: ", &mat)) {
					printf(" Matricula invalida.\n");
					break;
				}
				Alumno busqueda = { .matricula = mat };
				if (buscarDato(lista, &busqueda, compararMatricula)) {
					printf(" Error: La matricula %u ya existe en la lista.\n", mat);
					break;
				}
				Alumno *nuevo = crearAlumno(mat);
				if (nuevo) {
					insertarOrdenado(&lista, nuevo);
					printf(" Alumno registrado correctamente.\n");
				}
				break;
			}
			case 2:
				imprimirLista(lista, imprimirAlumno);
				break;

			case 3: {
				fn_comparar nuevaComp = seleccionarCampo("Seleccione miembro para reordenar");
				if (!nuevaComp) {
					printf(" Opcion invalida.\n");
					break;
				}
				int ord = 1;
				inputEntero("1. Ascendente  2. Descendente: ", &ord);
				ordenarLista(&lista, nuevaComp, (ord == 2) ? DESCENDENTE : ASCENDENTE);
				printf(" Lista reordenada exitosamente.\n");
				imprimirLista(lista, imprimirAlumno);
				break;
			}
			case 4:
				buscarAlumno(lista);
				break;

			case 5: {
				unsigned int mat = 0;
				inputEnteroSinSigno("\n Matricula del alumno a borrar: ", &mat);
				Alumno crit = { .matricula = mat };
				Alumno *encontrado = obtenerDato(lista, &crit, compararMatricula);
				if (encontrado) {
					eliminarDato(&lista, &crit, compararMatricula);
					free(encontrado);
					printf(" Alumno eliminado correctamente.\n");
				} else {
					printf(" No existe alumno con la matricula %u.\n", mat);
				}
				break;
			}
			case 6:
				printf("\n Finalizando programa...\n");
				break;

			default:
				printf(" Opcion invalida.\n");
		}
	} while(opcion != 6);

	eliminarLista(&lista, free);
	printf(" FIN DE PROGRAMA\n");
	return 0;
}

fn_comparar seleccionarCampo(const char *titulo)
{
	int op = 0;
	printf("\n %s:\n", titulo);
	printf(" 1. Matricula\n 2. Nombre\n 3. Semestres\n 4. Promedio\n");
	inputEntero(" Opcion: ", &op);
	switch(op) {
		case 1: return compararMatricula;
		case 2: return compararNombre;
		case 3: return compararSemestre;
		case 4: return compararPromedio;
	}
	return NULL;
}

void buscarAlumno(Lista lista)
{
	fn_comparar comp = seleccionarCampo("Criterio de busqueda");
	Alumno crit = {0};

	if (comp == compararMatricula)
		inputEnteroSinSigno(" Ingrese matricula: ", &crit.matricula);
	else if (comp == compararNombre)
		inputCadena(" Ingrese nombre: ", crit.nombre, MAX);
	else if (comp == compararSemestre)
		inputEntero(" Ingrese semestres: ", &crit.semestres);
	else if (comp == compararPromedio)
		inputFloat(" Ingrese promedio: ", &crit.promedio);
	else {
		printf(" Opcion invalida.\n");
		return;
	}

	int encontrados = 0;
	for (Nodo *aux = lista.inicio; aux; aux = aux->sig) {
		if (comp(&crit, aux->dato) == 0) {
			if (!encontrados)
				printf("\n--- Alumno(s) encontrado(s) ---\n");
			imprimirAlumno(aux->dato);
			printf("\n");
			encontrados++;
		}
	}
	if (!encontrados)
		printf(" No se encontro ningun alumno con ese criterio.\n");
}
