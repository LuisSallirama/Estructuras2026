include ../../../config.mk

includes = -I../nodo -I../lista -I../arbol
source   = $(wildcard *.c)
source_o = $(source:.c=.o)
libdir   = ../../../lib
output   = $(libdir)/libHeap.a

.PHONY: build clean

build:
	$(CC) $(CFLAGS) -c $(source) $(includes)
	-@$(call mkdir_p,$(libdir))
	-@$(RM) $(call fixpath,$(output))
	ar rcs $(output) $(source_o)
	@echo "Compilo Exitosamente!!!"

clean:
	-$(RM) $(source_o) $(call fixpath,$(output))
