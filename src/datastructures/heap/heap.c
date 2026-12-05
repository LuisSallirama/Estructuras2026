#include "heap.h"

// agregar al final y reacomodar
void insertarHeap(Heap *heap,void *dato)
{
	// agrandar el arreglo
	if( heap->cant!= 0)
	{
		void **aux = NULL;
		while(!aux)
		{
			aux = realloc(heap->datos, (heap->cant+1)*sizeof(void*));
		}
		heap->datos = aux;
	}
	// heap vacio: crear el arreglo
	else
	{
		heap->datos = calloc(1,sizeof(void*));
	}
	heap->datos[ heap->cant++] = dato;
	heapify_up(heap);
}

// sacar la raiz por mayor prio
void* removerHeap(Heap *heap)
{
	void *dato = NULL;
	if(heap->cant)
	{
		dato = heap->datos[0];
		// el ultimo pasa a la raiz
		heap->datos[0] = heap->datos[--heap->cant];
		// quedo vacio: liberar el arreglo
		if(heap->cant == 0)
		{
			free(heap->datos);
			heap->datos = NULL;
		}
		// achicar el arreglo
		else
			heap->datos = realloc(heap->datos, (heap->cant)*sizeof(void*));
		// bajar la nueva raiz
		heapify_down(heap);
	}
	return dato;
}



void imprimirHeap(Heap *heap,fn_imprimir imprimir)
{
	printf("\n HEAP:");
	for(int i=0;i< heap->cant ; i++)
	{
		printf(" ");
		imprimir(heap->datos[i]);
	}
}


// bajar nodos hasta su lugar
void intercambios(Heap *heap,Pila pila, int *arrNum)
{
	while(!pilaVacia(pila))
	{
		// sacar la posicion a revisar
		int padre = *(int*)pop(&pila);
		int cambio = padre;
		// hijos del padre
		int izq = 2*padre+1;
		int dch = 2*padre+2;
		// el hijo gana si comparar es igual a type
		if( dch < heap->cant && heap->comparar(heap->datos[dch],heap->datos[cambio]) == heap->type )
			cambio = dch;
		if( heap->comparar(heap->datos[izq],heap->datos[cambio])  == heap->type)
			cambio = izq;
		// intercambiar
		if( cambio != padre)
		{
			void *aux = heap->datos[padre];
			heap->datos[padre] =  heap->datos[cambio];
			heap->datos[cambio] =  aux;
			// si aun tiene hijos, seguir bajando
			if( cambio < heap->cant/2 )
				push(&pila,&arrNum[cambio]);
		}
	}
}


// reacomodar todo el heap
void heapify_up(Heap *heap)
{
	// con 0 o 1 ya es heap
	if(heap->cant<2)
		return;
	int *arrNum = calloc((heap->cant/2),sizeof(int));
	Pila pila = inicializarPila(-1);
	// meter todos los que no son hoja
	for(int i = 0; i < heap->cant/2 ; i++)
	{
		arrNum[i]=i;
		push(&pila,&arrNum[i]);
	}
	intercambios(heap,pila,arrNum);
	free(arrNum);
}


// bajar solo la raiz
void heapify_down(Heap *heap)
{
	if(heap->cant < 2)
		return;
	int *arrNum = calloc((heap->cant/2),sizeof(int));
	Pila pila = inicializarPila(-1);
	for(int i = 0; i < heap->cant/2 ; i++)
		arrNum[i]=i;
	// solo se mete la raiz
	push(&pila,&arrNum[0]);
	intercambios(heap,pila,arrNum);
	free(arrNum);
}


// quitar el de una posicion
void* eliminarPosHeap(Heap *heap,size_t pos)
{
	void *dato = NULL;
	if( pos < heap->cant )
	{
		dato = heap->datos[pos];
		// el ultimo ocupa su lugar
		heap->datos[pos] = heap->datos[--heap->cant];
		if(heap->cant == 0)
		{
			free(heap->datos);
			heap->datos = NULL;
		}
		else
			heap->datos = realloc(heap->datos,(heap->cant)*sizeof(void*));
		// puede subir o bajar: reacomodar todo
		heapify_up(heap);
	}
	return dato;
}

void vaciarHeap(Heap *heap,fn_free liberar)
{
	for(int i=0; i<heap->cant; i++)
	{
		if( liberar )
			liberar(heap->datos[i]);
	}
	free(heap->datos);
	heap->datos = NULL;
	heap->cant = 0;
}

// crear el nodo i con sus hijos izq y der
Nodoa* crearNodoHeap(Heap *heap,size_t i)
{
	if(i>=heap->cant)
		return NULL;
	Nodoa *nodo = crearNodoa(heap->datos[i]);
	nodo->izq = crearNodoHeap(heap, 2*i+1);
	nodo->dch = crearNodoHeap(heap,2*i + 2);
	return nodo;
}

// convertir el heap en arbol
Arbol heapAArbol(Heap *heap)
{
	Arbol arbol = inicializarArbol(heap->comparar);
	arbol.raiz = crearNodoHeap(heap,0);
	arbol.cant= heap->cant;
	return arbol;
}
