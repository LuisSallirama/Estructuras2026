#include "expresion.h"

static char* crearCaracter(char c)
{
	char *nuevo = malloc(sizeof(char));
	*nuevo = c;
	return nuevo;
}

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

int validarParentesis(const char *cadena)
{
	Pila pila = inicializarPila(-1);
	int valido = 1;

	for(int i = 0; cadena[i] != '\0' && valido; i++)
	{
		if(cadena[i] == '(')
			push(&pila,crearCaracter('('));
		else if(cadena[i] == ')')
		{
			if(pilaVacia(pila))
				valido = 0;
			else
				free(pop(&pila));
		}
	}

	if(!pilaVacia(pila))
		valido = 0;

	eliminarPila(&pila,free);
	return valido;
}

int validarExpresion(const char *infix)
{
	int esperoOperando = 1;
	int hayAlgo = 0;

	if(!validarParentesis(infix))
	{
		printf("Parentesis incorrectos\n");
		return 0;
	}

	for(int i = 0; infix[i] != '\0'; i++)
	{
		char c = infix[i];

		if(c == ' ')
			continue;
		hayAlgo = 1;

		if(isalpha((unsigned char)c))
		{
			if(!esperoOperando)
			{
				printf("Faltan operadores entre variables\n");
				return 0;
			}
			esperoOperando = 0;
		}
		else if(c == '(')
		{
			if(!esperoOperando)
			{
				printf("Falta un operador antes de (\n");
				return 0;
			}
		}
		else if(c == ')')
		{
			if(esperoOperando)
			{
				printf("Falta un operando antes de )\n");
				return 0;
			}
		}
		else if(esOperador(c))
		{
			if(esperoOperando)
			{
				printf("El operador %c no tiene operando a la izquierda\n",c);
				return 0;
			}
			esperoOperando = 1;
		}
		else
		{
			printf("Caracter no valido: %c\n",c);
			return 0;
		}
	}

	if(!hayAlgo)
	{
		printf("Expresion vacia\n");
		return 0;
	}
	if(esperoOperando)
	{
		printf("El ultimo operador no tiene operando a la derecha\n");
		return 0;
	}
	return 1;
}

// infix a postfix (presentacion Unidad IV)
void infixAPostfix(const char *infix,char *postfix)
{
	Pila pila = inicializarPila(-1);
	int j = 0;

	for(int i = 0; infix[i] != '\0'; i++)
	{
		char c = infix[i];

		if(c == ' ')
			continue;

		if(isalpha((unsigned char)c))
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
			free(pop(&pila));
		}
		else
		{
			// saco los de mayor o igual precedencia
			while(!pilaVacia(pila) && *(char*)peek(pila) != '(' &&
			      precedencia(*(char*)peek(pila)) >= precedencia(c))
			{
				char *op = pop(&pila);
				postfix[j++] = *op;
				free(op);
			}
			push(&pila,crearCaracter(c));
		}
	}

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

		if(esOperador(postfix[i]))
		{
			nodo->dch = pop(&pila);
			nodo->izq = pop(&pila);
		}
		push(&pila,nodo);
		arbol.cant++;
	}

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
		if(isalpha((unsigned char)c) && !capturada[(int)c])
		{
			char mensaje[16];
			sprintf(mensaje,"%c = ",c);
			while(!inputDouble(mensaje,&valores[(int)c]))
				printf("Numero no valido\n");
			capturada[(int)c] = 1;
		}
	}
}

double evaluarArbol(Nodoa *nodo,double valores[])
{
	char c = *(char*)nodo->dato;

	if(!esOperador(c))
		return valores[(int)c];

	double izq = evaluarArbol(nodo->izq,valores);
	double dch = evaluarArbol(nodo->dch,valores);

	if(c == '+')
		return izq + dch;
	if(c == '-')
		return izq - dch;
	if(c == '*')
		return izq * dch;
	if(c == '/')
	{
		if(dch == 0)
			printf("Ojo: division entre cero\n");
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
		if(isalpha((unsigned char)c))
		{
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
