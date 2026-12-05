 #include "biblioteca.h"

// pasar una letra a mayuscula
char mayus(char c)
{
	if(c >= 'a' && c <= 'z')
		return c - 'a' + 'A';
	return c;
}

// folding de cadenas: segmentos de 3 letras por su sector
int foldingCadena(char *cadena)
{
	int key = 0,sector = 1,sumatoria = 0;
	for(int i = 0; cadena[i] != '\0'; i++)
	{
		sumatoria += mayus(cadena[i]);
		if((i+1) % 3 == 0)
		{
			key += sector*sumatoria;
			sumatoria = 0;
			sector++;
		}
	}
	// sumar el segmento que sobro
	key += sector*sumatoria;
	return key;
}

// folding del isbn: grupos de 3 digitos por su sector
int foldingIsbn(void *data)
{
	char *isbn = ((Libro*)data)->isbn;
	int key = 0,sector = 1,grupo = 0,digitos = 0;
	for(int i = 0; isbn[i] != '\0'; i++)
	{
		// ignorar los guiones
		if(isbn[i] < '0' || isbn[i] > '9')
			continue;
		grupo = grupo*10 + (isbn[i] - '0');
		digitos++;
		if(digitos == 3)
		{
			key += sector*grupo;
			grupo = 0;
			digitos = 0;
			sector++;
		}
	}
	key += sector*grupo;
	return key;
}

int foldingTitulo(void *data)
{
	return foldingCadena(((Libro*)data)->titulo);
}

int foldingAutor(void *data)
{
	return foldingCadena(((Libro*)data)->autor);
}

// la fecha ya es un numero
int foldingFecha(void *data)
{
	return ((Libro*)data)->fecha;
}

// la clave es la inicial
int foldingInicialTitulo(void *data)
{
	return mayus(((Libro*)data)->titulo[0]);
}

int foldingInicialAutor(void *data)
{
	return mayus(((Libro*)data)->autor[0]);
}

int compararIsbn(void *a,void *b)
{
	return strcmp(((Libro*)a)->isbn,((Libro*)b)->isbn);
}

// sin importar mayusculas
int compararTituloIC(void *a,void *b)
{
	return strcmpIC(((Libro*)a)->titulo,((Libro*)b)->titulo);
}

int compararAutor(void *a,void *b)
{
	return strcmpIC(((Libro*)a)->autor,((Libro*)b)->autor);
}

int compararFecha(void *a,void *b)
{
	if(((Libro*)a)->fecha < ((Libro*)b)->fecha)
		return -1;
	if(((Libro*)a)->fecha > ((Libro*)b)->fecha)
		return 1;
	return 0;
}

int compararInicialTitulo(void *a,void *b)
{
	return mayus(((Libro*)a)->titulo[0]) - mayus(((Libro*)b)->titulo[0]);
}

int compararInicialAutor(void *a,void *b)
{
	return mayus(((Libro*)a)->autor[0]) - mayus(((Libro*)b)->autor[0]);
}

// orden del arbol: por fecha y si empatan por titulo
int ordenFecha(void *a,void *b)
{
	int cmp = compararFecha(a,b);
	if(cmp == 0)
		return compararTituloIC(a,b);
	return cmp;
}

// orden del arbol: por autor y si empatan por titulo
int ordenAutor(void *a,void *b)
{
	int cmp = compararAutor(a,b);
	if(cmp == 0)
		return compararTituloIC(a,b);
	return cmp;
}

// tabla vacia de 1000 con factor de carga entre 30% y 60%
void iniciarTabla(HashQTable *tabla,fn_folding folding,fn_comparar comparar)
{
	tabla->table = calloc(1000,sizeof(void*));
	tabla->len = 1000;
	tabla->cant = 0;
	tabla->min = 30;
	tabla->max = 60;
	tabla->fixed = (tabla->min + tabla->max)/2;
	tabla->folding = folding;
	tabla->comparar = comparar;
	tabla->imprimir = imprimirLibro;
	tabla->verbose = 0;
}

// remapear las 6 tablas
void remapTodas(Motor *motor)
{
	remap(&motor->isbn);
	remap(&motor->titulo);
	remap(&motor->autor);
	remap(&motor->fecha);
	remap(&motor->inicialTitulo);
	remap(&motor->inicialAutor);
}

// crear una tabla por cada clave y meter todos los libros
void crearMotor(Motor *motor)
{
	Acervo acervo = obtener_libros();

	iniciarTabla(&motor->isbn,foldingIsbn,compararIsbn);
	iniciarTabla(&motor->titulo,foldingTitulo,compararTituloIC);
	iniciarTabla(&motor->autor,foldingAutor,compararAutor);
	iniciarTabla(&motor->fecha,foldingFecha,compararFecha);
	iniciarTabla(&motor->inicialTitulo,foldingInicialTitulo,compararInicialTitulo);
	iniciarTabla(&motor->inicialAutor,foldingInicialAutor,compararInicialAutor);

	for(int i = 0; i < acervo.cantidad; i++)
	{
		Libro *libro = acervo.libros + i;
		fn_insertKey(&motor->isbn,libro);
		fn_insertKey(&motor->titulo,libro);
		fn_insertKey(&motor->autor,libro);
		fn_insertKey(&motor->fecha,libro);
		fn_insertKey(&motor->inicialTitulo,libro);
		fn_insertKey(&motor->inicialAutor,libro);
	}
	remapTodas(motor);
}

// pasar las coincidencias de una tabla al arbol
void guardarEnArbol(HashQTable *tabla,Libro *clave,Arbol *arbol)
{
	void *resultados[CANT_LIBROS];
	int n = fn_searchAll(tabla,clave,resultados);
	for(int i = 0; i < n; i++)
		insertarArbolO(arbol,resultados[i]);
}

// cada libro en su renglon
void imprimirRenglon(void *dato)
{
	printf("\n");
	imprimirLibro(dato);
}

// mostrar el arbol en orden ascendente
void mostrarArbol(Arbol *arbol)
{
	if(arbol->cant == 0)
		printf("\nNo se encontraron libros\n");
	else
	{
		imprimirOrden(*arbol,imprimirRenglon,ORDEN);
		printf("\n");
	}
	// liberar solo los nodos, los libros se quedan
	eliminarArbol(arbol,NULL);
}

void buscarIsbn(Motor *motor,char *isbn)
{
	Libro clave;
	strncpy(clave.isbn,isbn,MAX_ISBN-1);
	clave.isbn[MAX_ISBN-1] = '\0';
	Libro *libro = fn_searchKey(&motor->isbn,&clave);
	if(libro)
	{
		imprimirRenglon(libro);
		printf("\n");
	}
	else
		printf("\nNo se encontro el libro\n");
}

void buscarTitulo(Motor *motor,char *titulo)
{
	Libro clave;
	Arbol arbol = inicializarArbol(compararTituloIC);
	strncpy(clave.titulo,titulo,MAX_TITULO-1);
	clave.titulo[MAX_TITULO-1] = '\0';
	guardarEnArbol(&motor->titulo,&clave,&arbol);
	mostrarArbol(&arbol);
}

// una busqueda por cada inicial del rango
void buscarRangoTitulo(Motor *motor,char ini,char fin)
{
	Libro clave;
	Arbol arbol = inicializarArbol(compararTituloIC);
	for(char c = mayus(ini); c <= mayus(fin); c++)
	{
		clave.titulo[0] = c;
		clave.titulo[1] = '\0';
		guardarEnArbol(&motor->inicialTitulo,&clave,&arbol);
	}
	mostrarArbol(&arbol);
}

// los libros del autor ordenados por fecha
void buscarAutor(Motor *motor,char *autor)
{
	Libro clave;
	Arbol arbol = inicializarArbol(ordenFecha);
	strncpy(clave.autor,autor,MAX_AUTOR-1);
	clave.autor[MAX_AUTOR-1] = '\0';
	guardarEnArbol(&motor->autor,&clave,&arbol);
	mostrarArbol(&arbol);
}

void buscarRangoAutor(Motor *motor,char ini,char fin)
{
	Libro clave;
	Arbol arbol = inicializarArbol(ordenAutor);
	for(char c = mayus(ini); c <= mayus(fin); c++)
	{
		clave.autor[0] = c;
		clave.autor[1] = '\0';
		guardarEnArbol(&motor->inicialAutor,&clave,&arbol);
	}
	mostrarArbol(&arbol);
}

// los libros de ese año ordenados por titulo
void buscarFecha(Motor *motor,int fecha)
{
	Libro clave;
	Arbol arbol = inicializarArbol(compararTituloIC);
	clave.fecha = fecha;
	guardarEnArbol(&motor->fecha,&clave,&arbol);
	mostrarArbol(&arbol);
}

// una busqueda por cada año del rango
void buscarRangoFecha(Motor *motor,int ini,int fin)
{
	Libro clave;
	Arbol arbol = inicializarArbol(ordenFecha);
	for(int f = ini; f <= fin; f++)
	{
		clave.fecha = f;
		guardarEnArbol(&motor->fecha,&clave,&arbol);
	}
	mostrarArbol(&arbol);
}

// todos los libros que siguen en el acervo, por titulo
void mostrarLibros(Motor *motor)
{
	Arbol arbol = inicializarArbol(compararTituloIC);
	for(int i = 0; i < motor->isbn.len; i++)
	{
		void *dato = motor->isbn.table[i];
		if(dato != NULL && dato != &motor->isbn)
			insertarArbolO(&arbol,dato);
	}
	mostrarArbol(&arbol);
}

// quitar el libro de todas las tablas
int eliminarLibro(Motor *motor,char *isbn)
{
	Libro clave;
	strncpy(clave.isbn,isbn,MAX_ISBN-1);
	clave.isbn[MAX_ISBN-1] = '\0';
	Libro *libro = fn_searchKey(&motor->isbn,&clave);
	if(!libro)
		return 0;
	fn_deleteData(&motor->isbn,libro);
	fn_deleteData(&motor->titulo,libro);
	fn_deleteData(&motor->autor,libro);
	fn_deleteData(&motor->fecha,libro);
	fn_deleteData(&motor->inicialTitulo,libro);
	fn_deleteData(&motor->inicialAutor,libro);
	remapTodas(motor);
	return 1;
}

void liberarMotor(Motor *motor)
{
	free(motor->isbn.table);
	free(motor->titulo.table);
	free(motor->autor.table);
	free(motor->fecha.table);
	free(motor->inicialTitulo.table);
	free(motor->inicialAutor.table);
}
