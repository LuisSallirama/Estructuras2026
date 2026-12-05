include ../../../config.mk

includes   = -I../nodo
sourceNodo = ../nodo/Nodo.o
source     = $(wildcard *.c)
source_o   = $(source:.c=.o)
libdir     = ../../../lib
output     = $(libdir)/libLista.a

.PHONY: build clean

build:
	$(MAKE) -C ../nodo
	$(CC) $(CFLAGS) -c $(source) $(includes)
	-@$(call mkdir_p,$(libdir))
	-@$(RM) $(call fixpath,$(output))
	ar rcs $(output) $(source_o) $(sourceNodo)
	@echo "Compilo Exitosamente!!!"

clean:
	-$(RM) $(source_o) $(call fixpath,$(output))
