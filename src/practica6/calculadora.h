#ifndef CALCULADORA_H
#define CALCULADORA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <Pila.h>
#include <arbol.h>
#include <iostring.h>

#define MAX_EXP 128

int esLetra(char c);
int esOperador(char c);
int precedencia(char c);
int validarParentesis(const char *cadena);
int validarExpresion(const char *infix);
void infixAPostfix(const char *infix,char *postfix);
Arbol postfixAArbol(const char *postfix);
void capturarValores(const char *infix,double valores[]);
double evaluarArbol(Nodoa *nodo,double valores[]);
void imprimirConValores(const char *infix,double valores[]);
void imprimirCaracter(void *dato);

#endif
