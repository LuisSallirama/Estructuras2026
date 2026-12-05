include ../../config.mk

includes = -I../iostring -I../datastructures/nodo -I../datastructures/lista 
libdir   = ../../lib
libs     = -lLista -liostring
source   = $(wildcard *.c)
bindir   = ../../bin
output   = $(bindir)/practica4$(EXE)

.PHONY: build run rebuild clean

build:
	-@$(call mkdir_p,$(bindir))
	$(CC) $(CFLAGS) $(includes) $(source) -o $(output) -L$(libdir) $(libs)
	@echo "Compilo Exitosamente!!!"

run:
	$(call fixpath,$(output))

# Usar rebuild si se modifico algo en src/iostring o src/datastructures
rebuild:
	$(MAKE) -C ../iostring
	$(MAKE) -C ../datastructures/lista
	$(MAKE) build

clean:
	-$(RM) $(call fixpath,$(output))
