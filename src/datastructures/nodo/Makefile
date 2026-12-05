include ../../../config.mk

source   = $(wildcard *.c)
source_o = $(source:.c=.o)

.PHONY: build clean

build:
	$(CC) $(CFLAGS) -c $(source)
	@echo "Compilo Exitosamente!!!"

clean:
	-$(RM) $(source_o)
