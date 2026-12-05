#include "practica3.h"

char* crearCaracter(char c)
{
	char *nuevo = malloc(sizeof(char));
	*nuevo = c;
	return nuevo;
}

int esPalindromo(const char *cadena)
{
	Pila pila = inicializarPila(-1);
	int esPal = 1;

	for (const char *p = cadena; *p != '\0'; p++)
		if (!isspace((unsigned char)*p))
			push(&pila, crearCaracter((char)tolower((unsigned char)*p)));

	if (pilaVacia(pila))
		return 0;  

	for (const char *p = cadena; *p != '\0' && esPal; p++)
	{
		if (isspace((unsigned char)*p))
			continue;
		char *cima = pop(&pila);
		if (*cima != (char)tolower((unsigned char)*p))
			esPal = 0;
		free(cima);
	}

	eliminarPila(&pila, free);
	return esPal;
}

static char aperturaDe(char cierre)
{
	switch (cierre)
	{
		case ')': return '(';
		case '}': return '{';
		case ']': return '[';
	}
	return '\0';
}

int validarParentesis(const char *cadena)
{
	Pila pila = inicializarPila(-1);
	int valido = 1;

	for (const char *p = cadena; *p != '\0' && valido; p++)
	{
		char c = *p;
		if (c == '(' || c == '{' || c == '[')
			push(&pila, crearCaracter(c));
		else if (c == ')' || c == '}' || c == ']')
		{
			if (pilaVacia(pila))
				valido = 0;
			else
			{
				char *abierto = pop(&pila);
				if (*abierto != aperturaDe(c))
					valido = 0;
				free(abierto);
			}
		}
	}

	if (!pilaVacia(pila))
		valido = 0;

	eliminarPila(&pila, free);
	return valido;
}
