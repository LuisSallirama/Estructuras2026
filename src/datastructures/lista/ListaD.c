#include "ListaD.h"

ListaD inicializarListaD(void)
{
	return (ListaD){.inicio=NULL,.fin=NULL,.actual=NULL,.cant=0,.orden=NINGUNO,.circular=0,.comparar=NULL};
}

void insertarInicioD(ListaD *lista,void *dato)
{
	Nodod *nuevo = crearNodod(dato);
	if(!lista->inicio)
	{
		lista->inicio = lista->fin = nuevo;
		if(lista->circular)
		{
			nuevo->sig = nuevo;
			nuevo->ant = nuevo;
		}
	}
	else
	{
		nuevo->sig = lista->inicio;
		lista->inicio->ant = nuevo;
		lista->inicio = nuevo;
		if(lista->circular)
		{
			nuevo->ant = lista->fin;
			lista->fin->sig = nuevo;
		}
	}
	lista->cant++;
}

void insertarFinalD(ListaD *lista,void *dato)
{
	Nodod *nuevo = crearNodod(dato);
	if(!lista->inicio)
	{
		lista->inicio = lista->fin = nuevo;
		if(lista->circular)
		{
			nuevo->sig = nuevo;
			nuevo->ant = nuevo;
		}
	}
	else
	{
		nuevo->ant = lista->fin;
		lista->fin->sig = nuevo;
		lista->fin = nuevo;
		if(lista->circular)
		{
			nuevo->sig = lista->inicio;
			lista->inicio->ant = nuevo;
		}
	}
	lista->cant++;
}

void insertarEnPosicionD(ListaD *lista,void *dato,int pos)
{
	if(pos <= 0 || !lista->inicio)
	{
		insertarInicioD(lista,dato);
		return;
	}
	if(pos >= (int)lista->cant)
	{
		insertarFinalD(lista,dato);
		return;
	}

	Nodod *destino = lista->inicio;
	for(int i = 0; i < pos; i++)
		destino = destino->sig;

	Nodod *nuevo = crearNodod(dato);
	Nodod *anterior = destino->ant;

	nuevo->sig = destino;
	nuevo->ant = anterior;
	anterior->sig = nuevo;
	destino->ant = nuevo;

	lista->cant++;
}

void eliminarPosicionD(ListaD *lista,fn_free liberar,int pos)
{
	if(!lista->inicio || pos < 0 || pos >= (int)lista->cant)
		return;

	Nodod *nodo = lista->inicio;
	for(int i = 0; i < pos; i++)
		nodo = nodo->sig;

	if(lista->actual == nodo)
	{
		if(lista->cant > 1)
			lista->actual = (nodo->sig != nodo) ? nodo->sig : nodo->ant;
		else
			lista->actual = NULL;
	}

	if(lista->cant == 1)
	{
		lista->inicio = lista->fin = NULL;
	}
	else
	{
		nodo->ant->sig = nodo->sig;
		nodo->sig->ant = nodo->ant;
		if(nodo == lista->inicio)
			lista->inicio = nodo->sig;
		if(nodo == lista->fin)
			lista->fin = nodo->ant;
	}

	if(liberar)
		liberar(nodo->dato);
	free(nodo);
	lista->cant--;
}

void toggleCircularD(ListaD *lista)
{
	lista->circular = !lista->circular;
	if(!lista->inicio) return;

	if(lista->circular)
	{
		lista->fin->sig = lista->inicio;
		lista->inicio->ant = lista->fin;
	}
	else
	{
		lista->fin->sig = NULL;
		lista->inicio->ant = NULL;
	}
}

void avanzarActualD(ListaD *lista)
{
	if(!lista->actual) return;
	if(lista->actual->sig)
		lista->actual = lista->actual->sig;
}

void retrocederActualD(ListaD *lista)
{
	if(!lista->actual) return;
	if(lista->actual->ant)
		lista->actual = lista->actual->ant;
}

void reiniciarActualD(ListaD *lista)
{
	lista->actual = lista->inicio;
}

void insertarOrdenadoD(ListaD *lista,void *dato)
{
	if(!lista->inicio || lista->comparar(dato,lista->inicio->dato) < 0)
		insertarInicioD(lista,dato);
	else if( lista->comparar(dato,lista->fin->dato) > 0)
		insertarFinalD(lista,dato);
	else
	{
		Nodod *nuevo = crearNodod(dato);
		Nodod *q = lista->inicio;
		Nodod *p = q->sig;
		while( lista->comparar(dato,p->dato) > 0) 
		{
			q = p;
			p = p->sig;
		}
		q->sig = nuevo;
		nuevo->ant = q;
		nuevo->sig = p;
		p->ant = nuevo;
		lista->cant++;
	}	
}

void imprimirListaIFD(ListaD lista,fn_imprimir imprimir)
{
	if(!lista.inicio) return;
	Nodod *aux = lista.inicio;
	do
	{
		printf("\n");
		imprimir(aux->dato);
		aux = aux->sig;
	}while( aux && aux!= lista.inicio);
}

void imprimirListaFID(ListaD lista,fn_imprimir imprimir)
{
	if(!lista.inicio) return;
	Nodod *aux = lista.fin;
	do
	{
		printf("\n");
		imprimir(aux->dato);
		aux = aux->ant;
	}while( aux && aux!= lista.fin);
}

void eliminarListaD(ListaD *lista,fn_free liberar)
{
	if(!lista->inicio) return;
	Nodod *aux = lista->inicio;
	Nodod *sig;
	do
	{
		sig = aux->sig;
		if(liberar)
			liberar(aux->dato);
		free(aux);
		aux = sig;
	}while(aux && aux != lista->inicio);
	*lista = inicializarListaD();
}

void eliminarDatoD(ListaD *lista,void *dato,fn_comparar comparar)
{
	if(!lista->inicio) return;
	Nodod *aux = lista->inicio;
	int i = 0;
	do
	{
		if(comparar(aux->dato,dato) == 0)
		{
			eliminarPosicionD(lista,NULL,i);
			return;
		}
		aux = aux->sig;
		i++;
	}while(aux && aux != lista->inicio);
}

int buscarDatoD(ListaD lista,void *dato,fn_comparar comparar)
{
	if(!lista.inicio) return -1;
	Nodod *aux = lista.inicio;
	int i = 0;
	do
	{
		if(comparar(aux->dato,dato) == 0)
			return i;
		aux = aux->sig;
		i++;
	}while(aux && aux != lista.inicio);
	return -1;
}

void ordenarListaD(ListaD *lista,fn_comparar comparar,Orden orden)
{
	lista->comparar = comparar;
	lista->orden = orden;
	if(orden == NINGUNO || !lista->inicio)
		return;
	Nodod *i = lista->inicio;
	do
	{
		Nodod *cmp = i;
		for( Nodod *j = i->sig ; j && j != lista->inicio ; j = j->sig)
		{
			if(orden == ASCENDENTE && comparar(cmp->dato,j->dato)>0)
				cmp = j;
			else if(orden == DESCENDENTE && comparar(cmp->dato,j->dato)<0)
				cmp = j;
		}
		if(cmp!=i)
			swapNodod(i,cmp);
		i = i->sig;
	}while(i && i != lista->inicio);
}