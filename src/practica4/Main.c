#include <stdio.h>
#include <stdlib.h>
#include <Pila.h>
#include <iostring.h>
#include "Laberinto.h"


Pila* resolverLab(Laberinto lab, Coordenada origen,Coordenada destino);
void imprimirCamino(Pila *pila);

int main(void)
{
    Laberinto lab = crear_laberinto();
	Coordenada origen = {1,1};
	Coordenada destino = {25,24};
	unsigned int nuevasCoor = 0;

	inputEnteroSinSigno("\n Nuevas coordenadas? 1:Si 0:No : ",&nuevasCoor);
	if(nuevasCoor)
	{
		inputEntero("\n Captura Origen X: ",&origen.x);
		inputEntero(" Captura Origen Y: ",&origen.y);
		inputEntero("\n Captura Destino X: ",&destino.x);
		inputEntero(" Captura Destino Y: ",&destino.y);
		if(!celdaValida(lab,origen) || !celdaValida(lab,destino) ||
		   compararCoordenada(&origen,&destino) == 0)
		{
			printf("\n Coordenadas invalidas, se usan las de default\n");
			origen = (Coordenada){1,1};
			destino = (Coordenada){25,24};
		}
	}

	setOrigen(lab,origen);
	setDestino(lab,destino);

	Pila *pila = resolverLab(lab,origen,destino);

	imprimirLab(lab);

	if(pilaVacia(*pila))
		printf("\n No hay camino\n");
	else
		imprimirCamino(pila);

	liberarLaberinto(lab);
	eliminarPila(pila,free);
	free(pila);
    printf("\n\n FIN DE PROGRAMA\n\n");
    return 0;
}



Pila* resolverLab(Laberinto lab, Coordenada origen,Coordenada destino)
{
	Pila *pila = crearPila();
	*pila = inicializarPila(-1);
	Coordenada *punto;
	Movimientos mov;

	punto = crearCoordenada(origen.x,origen.y);
	push(pila,punto);

	while( !pilaVacia(*pila))
	{
		punto = (Coordenada*)peek(*pila);
		if( compararCoordenada(punto,&destino) == 0 )
			break;

		mov = movimientosPosibles(lab,*punto);

		if( bloqueado(mov) )
		{
			if(lab[punto->x][punto->y] != ORIGEN)
				lab[punto->x][punto->y] = CERRADO;
			free(pop(pila));
			continue;
		}

		Coordenada sig = *punto;
		if(mov.right)      sig.y++;
		else if(mov.left)  sig.y--;
		else if(mov.down)  sig.x++;
		else               sig.x--;   

		if(lab[sig.x][sig.y] != DESTINO)
			lab[sig.x][sig.y] = MIGAJA;
		push(pila,crearCoordenada(sig.x,sig.y));
	}
	return pila;
}


void imprimirCamino(Pila *pila)
{
	Pila aux = inicializarPila(-1);
	int i = 0;
	while(!pilaVacia(*pila))
		pushN(&aux,popN(pila));

	printf("\n Camino:\n");
	while(!pilaVacia(aux))
	{
		Nodo *nodo = popN(&aux);
		printf(" ");
		imprimirCoordenada(nodo->dato);
		if(++i % 8 == 0)
			printf("\n");
		pushN(pila,nodo);
	}
	printf("\n");
}
