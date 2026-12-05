#include "Laberinto.h"

static int libre(unsigned char celda)
{
	return celda == CAMINO || celda == DESTINO;
}

Movimientos movimientosPosibles(Laberinto lab,Coordenada punto)
{
	Movimientos movimientos = {0,0,0,0};
	//ARRIBA
	if( punto.x > 0 && libre(lab[punto.x-1][punto.y]) )
		movimientos.up = 1;
	//ABAJO
	if( punto.x < REN-1 && libre(lab[punto.x+1][punto.y]) )
		movimientos.down = 1;
	//DERECHA
	if( punto.y < COL-1 && libre(lab[punto.x][punto.y+1]) )
		movimientos.right = 1;
	//IZQUIERDA
	if( punto.y > 0 && libre(lab[punto.x][punto.y-1]) )
		movimientos.left = 1;
	return movimientos;
}


void imprimirMovimientos(Movimientos movimientos)
{
	printf("\n Movimientos:");
	if( movimientos.up == 1)
		printf(" ARRIBA");
	if( movimientos.down == 1)
		printf(" ABAJO");
	if( movimientos.right == 1)
		printf(" DERECHA");
	if( movimientos.left == 1)
		printf(" IZQUIERDA");
	if( bloqueado(movimientos) )
		printf(" NINGUNO");
}


int bloqueado(Movimientos mov)
{
	return !mov.up && !mov.down && !mov.left && !mov.right;
}
