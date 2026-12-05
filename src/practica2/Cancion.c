#include "Cancion.h"

Canciones cargarCanciones(void)
{
	static Cancion biblioteca[] = 
	{
		{"Despacito","Luis Fonsi",2017},
		{"Gangnam Style","PSY",2012},
		{"Fein","Travis Scott",2023},
		{"Shape of You","Ed Sheeran",2017},
		{"Bad Guy","Billie Eilish",2019},
		{"Blinding Lights","The Weeknd",2019},
		{"Uptown Funk","Bruno Mars",2014},
		{"Rolling in the Deep","Adele",2010},
		{"Someone Like You","Adele",2011},
		{"Hey Ya!","OutKast",2003},
		{"Levitating","Dua Lipa",2020},
		{"Sicko Mode","Travis Scott",2018},
		{"Old Town Road","Lil Nas X",2019},
		{"HUMBLE.","Kendrick Lamar",2017},
		{"Viva la Vida","Coldplay",2008}
	};	
	static Canciones canciones;
	canciones.cancion = biblioteca;
	canciones.cant = sizeof(biblioteca)/sizeof(Cancion);
	return canciones;
}

void imprimirCanciones(Canciones canciones)
{
	printf("\n Canciones TOTAL:%d",(int)canciones.cant);
	for(int i = 0 ; i< (int)canciones.cant; i++)
	{
		printf("\n[%d]",i);
		imprimirCancion(&canciones.cancion[i]);
	}
}

void imprimirCancion(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);
	printf("| %-20s ",cancion->autor);
	printf("| %hu ",cancion->release_date);
}

void imprimirNombre(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);	
}

Cancion* copiarCancion(Cancion *original)
{
	Cancion *copia = malloc(sizeof(Cancion));
	*copia = *original;
	return copia;
}