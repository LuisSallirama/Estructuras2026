#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <ListaD.h>
#include "Cancion.h"

void mostrarEncabezado(ListaD *lista)
{
	char *ant = "Ninguna";
	char *act = "Ninguna";
	char *sig = "Ninguna";

	if(lista->actual)
	{
		act = ((Cancion*)lista->actual->dato)->nombre;
		if(lista->actual->ant)
			ant = ((Cancion*)lista->actual->ant->dato)->nombre;
		if(lista->actual->sig)
			sig = ((Cancion*)lista->actual->sig->dato)->nombre;
	}
	printf("\n%s <<-- %s -->> %s\n",ant,act,sig);
}

void mostrarListaReproduccion(ListaD *lista)
{
	if(!lista->inicio)
	{
		printf("\n La lista de reproduccion esta vacia.");
		return;
	}
	Nodod *aux = lista->inicio;
	int i = 0;
	do
	{
		printf("\n%s[%d] ",(aux==lista->actual)?"-> ":"   ",i);
		imprimirCancion(aux->dato);
		aux = aux->sig;
		i++;
	}while(aux && aux != lista->inicio);
}

int main(void)
{
    int option,corre_programa;
    ListaD reproduccion = inicializarListaD();

	Canciones canciones = cargarCanciones();
	corre_programa=1;
    while(corre_programa)
    {
        mostrarEncabezado(&reproduccion);
        printf("\n\r [BUCLE: %s]", reproduccion.circular ? "ACTIVO" : "INACTIVO");
        printf("\n\r [0] BUCLE");
        printf("\n\r [1] ANTERIOR");
        printf("\n\r [2] SIGUIENTE");
        printf("\n\r [3] AGREGAR CANCION");
        printf("\n\r [4] MOSTRAR LISTA DE REPRODUCCION");
        printf("\n\r [5] QUITAR CANCION");
        printf("\n\r [6] REINICIAR REPRODUCCION");
        printf("\n\r [7] TERMINAR PROGRAMA");

        printf("\n\r Escoge opcion: ");
        if(!scanf("%d",&option)) { option = -1; }
		clear_buffer();
		switch(option)
        {
        case 0:
                toggleCircularD(&reproduccion);
                printf("\n Bucle %s.", reproduccion.circular ? "activado" : "desactivado");
                break;

        case 1:
                if(!reproduccion.actual)
                    printf("\n No hay canciones en reproduccion.");
                else
                    retrocederActualD(&reproduccion);
                break;

        case 2:
                if(!reproduccion.actual)
                    printf("\n No hay canciones en reproduccion.");
                else
                    avanzarActualD(&reproduccion);
                break;

        case 3:
        {
                int idxCancion, pos;
                imprimirCanciones(canciones);
                printf("\n Selecciona una cancion: ");
                if(!scanf("%d",&idxCancion)) { idxCancion = -1; }
                clear_buffer();

                if(idxCancion < 0 || idxCancion >= (int)canciones.cant)
                {
                    printf("\n Opcion invalida.");
                    break;
                }

                printf("\n Lista de reproduccion actual:");
                mostrarListaReproduccion(&reproduccion);

                printf("\n\n En que posicion deseas agregarla? (0 a %d): ", (int)reproduccion.cant);
                if(!scanf("%d",&pos)) { pos = -1; }
                clear_buffer();

                if(pos < 0 || pos > (int)reproduccion.cant)
                {
                    printf("\n Posicion invalida.");
                    break;
                }

                Cancion *copia = copiarCancion(&canciones.cancion[idxCancion]);
                insertarEnPosicionD(&reproduccion, copia, pos);

                if(!reproduccion.actual)
                    reiniciarActualD(&reproduccion);

                printf("\n Cancion agregada.");
                break;
        }

        case 4:
                mostrarListaReproduccion(&reproduccion);
                break;

        case 5:
        {
                int pos;
                if(reproduccion.cant == 0)
                {
                    printf("\n La lista de reproduccion esta vacia.");
                    break;
                }
                mostrarListaReproduccion(&reproduccion);
                printf("\n\n Selecciona la cancion a quitar: ");
                if(!scanf("%d",&pos)) { pos = -1; }
                clear_buffer();

                if(pos < 0 || pos >= (int)reproduccion.cant)
                {
                    printf("\n Posicion invalida.");
                    break;
                }

                eliminarPosicionD(&reproduccion, free, pos);
                printf("\n Cancion eliminada.");
                break;
        }

        case 6:
                reiniciarActualD(&reproduccion);
                break;

        case 7:
                corre_programa=0;
                break;

        default:
                printf("\n Opcion invalida.");
                break;
        }
		printf("\n\nENTER PARA CONTINUAR...");
		clear_buffer();
    }

    eliminarListaD(&reproduccion, free);
    printf("\n FIN DE PROGRAMA \n\r");
    return 0;
}