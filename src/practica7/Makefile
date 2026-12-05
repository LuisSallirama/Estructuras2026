include ../../config.mk

includes = -I../iostring -I../datastructures/nodo -I../datastructures/lista -I../datastructures/arbol -I../datastructures/heap
libdir   = ../../lib
libs     = -lHeap -lArbol -lLista -liostring
source   = $(wildcard *.c)
bindir   = ../../bin
output   = $(bindir)/practica7$(EXE)

.PHONY: build run rebuild clean

build:
	-@$(call mkdir_p,$(bindir))
	$(CC) $(CFLAGS) $(includes) $(source) -o $(output) -L$(libdir) $(libs)
	@echo "Compilo Exitosamente!!!"

run:
	$(call fixpath,$(output))

rebuild:
	$(MAKE) -C ../iostring
	$(MAKE) -C ../datastructures/lista
	$(MAKE) -C ../datastructures/arbol
	$(MAKE) -C ../datastructures/heap
	$(MAKE) build

clean:
	-$(RM) $(call fixpath,$(output))
