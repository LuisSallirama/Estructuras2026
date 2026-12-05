# Makefile general: compila librerias y todas las practicas.
#   mingw32-make            -> compila todo
#   mingw32-make practica4  -> compila solo librerias + practica4
#   mingw32-make clean      -> borra objetos, librerias y ejecutables
PRACTICAS = practica1 practica2 practica3 practica4 practica5 practica6 practica7 practica8 taller4

.PHONY: all libs $(PRACTICAS) clean

all: libs $(PRACTICAS)

libs:
	$(MAKE) -C src/iostring
	$(MAKE) -C src/datastructures/nodo
	$(MAKE) -C src/datastructures/lista
	$(MAKE) -C src/datastructures/arbol
	$(MAKE) -C src/datastructures/heap
	$(MAKE) -C src/datastructures/hash

$(PRACTICAS): libs
	$(MAKE) -C src/$@

clean:
	$(MAKE) -C src/iostring clean
	$(MAKE) -C src/datastructures/nodo clean
	$(MAKE) -C src/datastructures/lista clean
	$(MAKE) -C src/datastructures/arbol clean
	$(MAKE) -C src/datastructures/heap clean
	$(MAKE) -C src/datastructures/hash clean
	$(foreach p,$(PRACTICAS),$(MAKE) -C src/$(p) clean &&) echo Limpio
