#include "impresora.h"

Doc* crearDoc(void)
{
	char *nombres[] = {"Tarea","Reporte","Practica","Examen","Taller","Factura","Resumen","Proyecto"};
	Doc *doc = malloc( sizeof(Doc) );
	doc->base = nombres[rand() % 8];
	doc->paginas = rand()%100 + 1;
	return doc;
}

// comparar por paginas: -1, 0 o 1
int compararDoc(void *pa,void *pb)
{
	Doc *a = pa;
	Doc *b = pb;
	if(a->paginas<b->paginas)
		return -1;
	if(a->paginas > b->paginas)
		return 1;
	return 0;
}

void imprimirDoc(void *dato)
{
	Doc *doc = dato; 
	printf("%s.pdf(%d)", doc->base, doc->paginas);
}

void mostrarPrimeros(Heap *heap)
{
	printf("\nCola:");
	for(int i = 0;i < heap->cant && i<5; i++)
	{
		printf(" ");
		imprimirDoc(heap->datos[i]);
	}
	printf("\n");
}

void mostrarCola(Heap *heap)
{
	if(heap->cant == 0)
	{
		printf("La cola esta vacia\n");
		return;
	}
	printf("\nArreglo:");
	imprimirHeap(heap, imprimirDoc);
	printf("\n\nArbol:\n");
	Arbol arbol = heapAArbol(heap);
	imprimirArbol(arbol,imprimirDoc);
	eliminarArbol(&arbol, NULL);
	printf("\n");
}
