#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include "biblioteca.h"

int main(void)
{
	Motor motor;
	int opcion = 0;
	int sub;
	int ini,fin;
	char cini,cfin;
	char texto[100];

	crearMotor(&motor);

	do
	{
		printf("\nBiblioteca\n");
		printf("1. buscar por isbn\n");
		printf("2. buscar por titulo\n");
		printf("3. buscar por autor\n");
		printf("4. buscar por fecha\n");
		printf("5. eliminar libro\n");
		printf("6. mostrar todos los libros\n");
		printf("0. terminar programa\n");
		if(!inputEntero("Opcion: ",&opcion))
			opcion = -1;

		switch(opcion)
		{
			case 1:
				inputCadena("ISBN: ",texto,100);
				buscarIsbn(&motor,texto);
				break;

			case 2:
				printf("\n1. por titulo\n");
				printf("2. por rango de iniciales\n");
				if(!inputEntero("Opcion: ",&sub))
					sub = -1;
				if(sub == 1)
				{
					inputCadena("Titulo: ",texto,100);
					buscarTitulo(&motor,texto);
				}
				else if(sub == 2)
				{
					inputChar("Inicial menor: ",&cini);
					inputChar("Inicial mayor: ",&cfin);
					buscarRangoTitulo(&motor,cini,cfin);
				}
				else
					printf("Opcion invalida\n");
				break;

			case 3:
				printf("\n1. por autor\n");
				printf("2. por rango de iniciales\n");
				if(!inputEntero("Opcion: ",&sub))
					sub = -1;
				if(sub == 1)
				{
					inputCadena("Autor: ",texto,100);
					buscarAutor(&motor,texto);
				}
				else if(sub == 2)
				{
					inputChar("Inicial menor: ",&cini);
					inputChar("Inicial mayor: ",&cfin);
					buscarRangoAutor(&motor,cini,cfin);
				}
				else
					printf("Opcion invalida\n");
				break;

			case 4:
				printf("\n1. por fecha\n");
				printf("2. por rango de fechas\n");
				if(!inputEntero("Opcion: ",&sub))
					sub = -1;
				if(sub == 1)
				{
					inputEntero("Fecha: ",&ini);
					buscarFecha(&motor,ini);
				}
				else if(sub == 2)
				{
					inputEntero("Fecha menor: ",&ini);
					inputEntero("Fecha mayor: ",&fin);
					buscarRangoFecha(&motor,ini,fin);
				}
				else
					printf("Opcion invalida\n");
				break;

			case 5:
				printf("\n1. eliminar por isbn\n");
				printf("2. regresar\n");
				if(!inputEntero("Opcion: ",&sub))
					sub = -1;
				if(sub == 1)
				{
					inputCadena("ISBN: ",texto,100);
					if(eliminarLibro(&motor,texto))
						printf("Libro eliminado\n");
					else
						printf("No se encontro el libro\n");
				}
				break;

			case 6:
				mostrarLibros(&motor);
				break;

			case 0:
				liberarMotor(&motor);
				printf("Fin\n");
				break;

			default:
				printf("Opcion invalida\n");
		}
	}while(opcion != 0);

	return 0;
}
