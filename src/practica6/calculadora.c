#include "calculadora.h"

static char* crearCaracter(char c)
{
	char *nuevo = malloc(sizeof(char));
	*nuevo = c;
	return nuevo;
}

// regresa 1 si es letra
int esLetra(char c)
{
	if((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
		return 1;
	return 0;
}

// regresa 1 si es operador
int esOperador(char c)
{
	return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int precedencia(char c)
{
	if(c == '^')
		return 3;
	if(c == '*' || c == '/')
		return 2;
	if(c == '+' || c == '-')
		return 1;
	return 0;
}

// revisar los parentesis con una pila
int validarParentesis(const char *cadena)
{
	Pila pila = inicializarPila(-1);
	int valido = 1;

	for(int i = 0; cadena[i] != '\0' && valido; i++)
	{
		if(cadena[i] == '(')
			push(&pila,crearCaracter('('));
		// cierra: sacar de la pila
		else if(cadena[i] == ')')
		{
			if(pilaVacia(pila))
				valido = 0;
			else
				free(pop(&pila));
		}
	}

	// sobraron parentesis abiertos
	if(!pilaVacia(pila))
		valido = 0;

	eliminarPila(&pila,free);
	return valido;
}

// revisar que todos los operadores sean binarios
int validarExpresion(const char *infix)
{
	// 1 = se espera letra o (
	int esperoOperando = 1;
	int hayAlgo = 0;

	if(!validarParentesis(infix))
		return 0;

	for(int i = 0; infix[i] != '\0'; i++)
	{
		char c = infix[i];

		if(c == ' ')
			continue;
		hayAlgo = 1;

		if(esLetra(c))
		{
			if(!esperoOperando)
				return 0;
			esperoOperando = 0;
		}
		else if(c == '(')
		{
			if(!esperoOperando)
				return 0;
		}
		else if(c == ')')
		{
			if(esperoOperando)
				return 0;
		}
		// el operador necesita operando a la izquierda
		else if(esOperador(c))
		{
			if(esperoOperando)
				return 0;
			esperoOperando = 1;
		}
		// caracter no valido
		else
			return 0;
	}

	// vacia o termina en operador
	if(!hayAlgo || esperoOperando)
		return 0;
	return 1;
}

// convertir de infix a postfix
void infixAPostfix(const char *infix,char *postfix)
{
	Pila pila = inicializarPila(-1);
	int j = 0;

	for(int i = 0; infix[i] != '\0'; i++)
	{
		char c = infix[i];

		if(c == ' ')
			continue;

		if(esLetra(c))
		{
			postfix[j++] = c;
		}
		else if(c == '(')
		{
			push(&pila,crearCaracter(c));
		}
		else if(c == ')')
		{
			while(!pilaVacia(pila) && *(char*)peek(pila) != '(')
			{
				char *op = pop(&pila);
				postfix[j++] = *op;
				free(op);
			}
			// descartar el (
			free(pop(&pila));
		}
		else
		{
			// sacar los de mayor o igual precedencia
			while(!pilaVacia(pila) && *(char*)peek(pila) != '(' &&
			      precedencia(*(char*)peek(pila)) >= precedencia(c))
			{
				char *op = pop(&pila);
				postfix[j++] = *op;
				free(op);
			}
			// meter el operador nuevo
			push(&pila,crearCaracter(c));
		}
	}

	// vaciar lo que quedo en la pila
	while(!pilaVacia(pila))
	{
		char *op = pop(&pila);
		postfix[j++] = *op;
		free(op);
	}
	postfix[j] = '\0';
}


Arbol postfixAArbol(const char *postfix)
{
	Arbol arbol = inicializarArbol(NULL);
	Pila pila = inicializarPila(-1);

	for(int i = 0; postfix[i] != '\0'; i++)
	{
		Nodoa *nodo = crearNodoa(crearCaracter(postfix[i]));

		// operador, sus hijos salen de la pila
		if(esOperador(postfix[i]))
		{
			// el primero que sale es el derecho
			nodo->dch = pop(&pila);
			nodo->izq = pop(&pila);
		}
		// meter el nodo a la pila
		push(&pila,nodo);
		arbol.cant++;
	}

	// lo que queda es la raiz
	arbol.raiz = pop(&pila);
	eliminarPila(&pila,NULL);
	return arbol;
}

void capturarValores(const char *infix,double valores[])
{
	int capturada[128] = {0};

	for(int i = 0; infix[i] != '\0'; i++)
	{
		char c = infix[i];
		if(esLetra(c) && !capturada[(int)c])
		{
			printf("%c = ",c);
			while(!inputDouble("",&valores[(int)c]))
				printf("Numero no valido\n%c = ",c);
			// marcar como ya capturada
			capturada[(int)c] = 1;
		}
	}
}

double evaluarArbol(Nodoa *nodo,double valores[])
{
	char c = *(char*)nodo->dato;

	// hoja, valor de la variable
	if(!esOperador(c))
		return valores[(int)c];

	// primero izquierdo y derecho
	double izq = evaluarArbol(nodo->izq,valores);
	double dch = evaluarArbol(nodo->dch,valores);

	// operar
	if(c == '+')
		return izq + dch;
	if(c == '-')
		return izq - dch;
	if(c == '*')
		return izq * dch;
	if(c == '/')
	{
		if(dch == 0)
			printf("division entre cero\n");
		return izq / dch;
	}
	return pow(izq,dch);
}

void imprimirConValores(const char *infix,double valores[])
{
	for(int i = 0; infix[i] != '\0'; i++)
	{
		char c = infix[i];
		if(c == ' ')
			continue;
		if(esLetra(c))
		{
			// negativos entre parentesis
			if(valores[(int)c] < 0)
				printf("(%g)",valores[(int)c]);
			else
				printf("%g",valores[(int)c]);
		}
		else
			printf("%c",c);
	}
}

void imprimirCaracter(void *dato)
{
	printf("%c",*(char*)dato);
}
