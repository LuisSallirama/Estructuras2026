#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include "impresora.h"

int main(void)
{
	Heap heap = {NULL, 0,HEAPMIN, compararDoc};
	Doc *doc;
	int opcion = 0;
	int pos;

	do
	{
		mostrarPrimeros(&heap);
		printf("1. cambiar prioridad\n");
		printf("2. mostrar cola de impresion\n");
		printf("3. agregar archivo\n");
		printf("4. imprimir archivo\n");
		printf("5. eliminar archivo\n");
		printf("6. eliminar los archivos\n");
		printf("7. terminar programa\n");
		if( !inputEntero("Opcion: ",&opcion))
			opcion = -1;

		switch(opcion)
		{
			case 1:
				heap.type= -heap.type;
				heapify_up(&heap);
				if(heap.type==HEAPMIN)
					printf("Prioridad: menos paginas \n");
				else
					printf("Prioridad: mas paginas \n");
				break;

			case 2:
				mostrarCola(&heap);
				break;

			case 3:
				doc = crearDoc();
				printf("Nuevo archivo: ");
				imprimirDoc(doc);
				printf("\n");  
				insertarHeap(&heap, doc);
				break;

			case 4:
				doc =removerHeap(&heap);
				if(!doc)
				{
					printf("La cola esta vacia\n");
					break;
				}
				printf("Imprimiendo: ");
				imprimirDoc(doc);
				printf("\n");
				free(doc);
				break;

			case 5:
				if(heap.cant==0 )
				{
					printf("La cola esta vacia\n");
					break;
				}
				for(int i=0; i < heap.cant; i++)
				{
					printf("%d. ", i);
					imprimirDoc(heap.datos[i]);
					printf("\n");
				}
				inputEntero("Archivo a eliminar: ", &pos);
				if(pos<0 || pos >= heap.cant)
				{
					printf("Opcion invalida\n");
					break;
				}
				doc = eliminarPosHeap( &heap,pos);
				printf("Eliminado: ");
				imprimirDoc(doc);
				printf("\n");
				free(doc);
				break;

			case 6:
				vaciarHeap(&heap, free);
				printf("Cola vacia\n");
				break;

			case 7:
				vaciarHeap(&heap,free);
				printf("cerrao\n");
				break;

			default:
				printf("Opcion invalida\n");
		}
	}while( opcion!=7 );

	return 0;
}
