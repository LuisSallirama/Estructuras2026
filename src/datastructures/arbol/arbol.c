#include "arbol.h"


size_t altura(Arbol arbol)
{
	Arbol arbol_izq,arbol_dch;
	size_t hd,hi;
	if(!arbol.raiz)
		return 0;
	if(!arbol.raiz->izq && !arbol.raiz->dch)
		return 1;
	arbol_izq.raiz = arbol.raiz->izq;
	arbol_dch.raiz = arbol.raiz->dch;
	hi = altura(arbol_izq);
	hd = altura(arbol_dch);
	if( hi>hd )
		return hi + 1;
	else
		return hd + 1;
}


size_t alturaI(Arbol arbol)
{
	size_t max_altura = 0;

	if (!arbol.raiz)
		return max_altura;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);

			if (pila.cant > max_altura)
				max_altura = pila.cant;

			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);

			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = pop(&pila);
		}
	}

	return max_altura;
}


void preordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			printf(" ");
			imprimir(actual->dato);
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = pop(&pila);
		}
	}
}


void ordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = pop(&pila);
			printf(" ");
			imprimir(padre->dato);
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = padre;
		}
	}
}


void postordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
			{
				printf(" ");
				imprimir(padre->dato);
				ultimo_visitado = pop(&pila);
			}
		}
	}
}


void preorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	printf(" ");
	imprimir(raiz->dato);
	preorden(raiz->izq,imprimir);
	preorden(raiz->dch,imprimir);
}

void orden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	orden(raiz->izq,imprimir);
	printf(" ");
	imprimir(raiz->dato);
	orden(raiz->dch,imprimir);
}


void inverso(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	inverso(raiz->dch,imprimir);
	printf(" ");
	imprimir(raiz->dato);
	inverso(raiz->izq,imprimir);
}

void postorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	postorden(raiz->izq,imprimir);
	postorden(raiz->dch,imprimir);
	printf(" ");
	imprimir(raiz->dato);
}


void imprimirOrden(Arbol arbol,fn_imprimir imprimir,int opcion)
{
	switch(opcion)
	{
		case PREORDEN:
			preordenI(arbol,imprimir);
			break;
		case ORDEN:
			ordenI(arbol,imprimir);
			break;
		case INVERSO:
			inverso(arbol.raiz,imprimir);
			break;
		case POSTORDEN:
			postordenI(arbol,imprimir);
			break;
	}
}

void imprimir_arbol(Nodoa* nodo, int nivel,fn_imprimir imprimir)
{
    int i;
    if (nodo != NULL)
        {
        printf(" ");
		imprimir(nodo->dato);
        if(nodo->dch)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____R ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->dch, nivel + 1,imprimir);
        }
        if(nodo->izq)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
                printf(" |      ");
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____L ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->izq, nivel + 1,imprimir);
        }
    }
}

void imprimirArbol(Arbol arbol,fn_imprimir imprimir)
{
	imprimir_arbol(arbol.raiz,0,imprimir);
}
// practica 5

Arbol inicializarArbol(fn_comparar comparar)
{
	return (Arbol){.raiz=NULL,.cant=0,.orden=ASCENDENTE,.comparar=comparar};
}

// compara dos datos tomando en cuenta si el arbol esta volteado (flip)
// si orden es ascendente se queda igual, descendente se invierte
static int compararOrden(Arbol *arbol,void *a,void *b)
{
	return arbol->comparar(a,b) * arbol->orden;
}


//Taller 4
void insertarArbolO(Arbol *arbol,void *dato)
{
	Nodoa *nuevo = crearNodoa(dato);
	Nodoa *padre = NULL;
	Nodoa *actual = arbol->raiz;

	while(actual)
	{
		padre = actual;
		if(compararOrden(arbol,dato,actual->dato) < 0)
			actual = actual->izq;
		else
			actual = actual->dch;   
	}

	// si no hay padre el nuevo es la raiz
	if(!padre)
		arbol->raiz = nuevo;
	else if(compararOrden(arbol,dato,padre->dato) < 0)
		padre->izq = nuevo;         // colgar a la izquierda del padre
	else
		padre->dch = nuevo;         // colgar a la derecha del padre
	arbol->cant++;
}
void flipArbol(Arbol *arbol)
{
	if(!arbol->raiz)
		return;

	// uso una pila para ir visitando todos los nodos
	Pila pila = inicializarPila(-1);
	push(&pila,arbol->raiz);

	while(!pilaVacia(pila))
	{
		Nodoa *nodo = pop(&pila);

		// cambio el hijo izquierdo por el derecho
		Nodoa *aux = nodo->izq;
		nodo->izq = nodo->dch;
		nodo->dch = aux;

		// meto los hijos a la pila para voltearlos tambien
		if(nodo->izq)
			push(&pila,nodo->izq);
		if(nodo->dch)
			push(&pila,nodo->dch);
	}

	// ahora los mayores estan a la izquierda, cambio el orden
	// para que insertar y buscar sigan funcionando
	arbol->orden = -arbol->orden;
}

void* buscarArbol(Arbol *arbol,void *dato)
{
	Nodoa *actual = arbol->raiz;

	while(actual)
	{
		int cmp = compararOrden(arbol,dato,actual->dato);
		if(cmp == 0)
			return actual->dato;    // encontrado
		if(cmp < 0)
			actual = actual->izq;   // es menor, busco izq
		else
			actual = actual->dch;   // es mayor, busco der
	}
	return NULL;                    
}


int eliminarDatoArbol(Arbol *arbol,void *dato,fn_free liberar)
{
	Nodoa *padre = NULL, *actual = arbol->raiz;
	int cmp;
	//buscar nodo y padre
	while(actual && (cmp = compararOrden(arbol,dato,actual->dato)) != 0)
	{
		padre = actual;
		if(cmp < 0)
			actual = actual->izq;
		else
			actual = actual->dch;
	}
	if(!actual)
		return 0;

	if(liberar)
		liberar(actual->dato);

	if(actual->izq && actual->dch)
	{
		
		Nodoa *padreSuc = actual, *suc = actual->dch;
		while(suc->izq)
		{
			padreSuc = suc;
			suc = suc->izq;
		}
		actual->dato = suc->dato;
		if(padreSuc == actual)
			padreSuc->dch = suc->dch;
		else
			padreSuc->izq = suc->dch;
		free(suc);
	}
	else
	{
		//CASO 0 o 1 HIJO: el padre apunta al unico hijo (o a NULL)
		Nodoa *hijo;
		if(actual->izq)
			hijo = actual->izq;
		else
			hijo = actual->dch;
		if(!padre)
			arbol->raiz = hijo;
		else if(padre->izq == actual)
			padre->izq = hijo;
		else
			padre->dch = hijo;
		free(actual);
	}
	arbol->cant--;
	return 1;
}

//FE = der - izq
int factorEquilibrio(Nodoa *nodo)
{
	if(!nodo)
		return 0;
	Arbol izq = {.raiz = nodo->izq};
	Arbol dch = {.raiz = nodo->dch};
	return (int)altura(dch) - (int)altura(izq);
}

int arbolBalanceado(Arbol arbol)
{
	if(!arbol.raiz)
		return 1;
	int fe = factorEquilibrio(arbol.raiz);
	if(fe < -1 || fe > 1)
		return 0;
	Arbol izq = {.raiz = arbol.raiz->izq};
	Arbol dch = {.raiz = arbol.raiz->dch};
	return arbolBalanceado(izq) && arbolBalanceado(dch);
}

static void guardarOrden(Nodoa *nodo,void **datos,int *i)
{
	if(!nodo)
		return;
	guardarOrden(nodo->izq,datos,i);
	datos[(*i)++] = nodo->dato;
	guardarOrden(nodo->dch,datos,i);
}

static Nodoa* construir(void **datos,int ini,int fin,fn_copiar copiar)
{
	if(ini > fin)
		return NULL;
	int mitad = (ini + fin) / 2;
	Nodoa *nodo;
	if(copiar)
		nodo = crearNodoa(copiar(datos[mitad]));
	else
		nodo = crearNodoa(datos[mitad]);
	nodo->izq = construir(datos,ini,mitad-1,copiar);
	nodo->dch = construir(datos,mitad+1,fin,copiar);
	return nodo;
}

Arbol equilibrarArbol(Arbol arbol,fn_copiar copiar)
{
	Arbol nuevo = inicializarArbol(arbol.comparar);
	nuevo.orden = arbol.orden;
	if(!arbol.raiz)
		return nuevo;
	void **datos = malloc(sizeof(void*) * arbol.cant);
	int n = 0;
	guardarOrden(arbol.raiz,datos,&n);
	nuevo.raiz = construir(datos,0,n-1,copiar);
	nuevo.cant = n;
	free(datos);
	return nuevo;
}

static void liberarPostorden(Nodoa *nodo,fn_free liberar)
{
	if(!nodo)
		return;
	liberarPostorden(nodo->izq,liberar);
	liberarPostorden(nodo->dch,liberar);
	if(liberar)
		liberar(nodo->dato);
	free(nodo);
}

void eliminarArbol(Arbol *arbol,fn_free liberar)
{
	liberarPostorden(arbol->raiz,liberar);
	arbol->raiz = NULL;
	arbol->cant = 0;
}
