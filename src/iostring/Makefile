include ../../config.mk

source   = $(wildcard *.c)
source_o = $(source:.c=.o)
libdir   = ../../lib
output   = $(libdir)/libiostring.a

.PHONY: build clean

build:
	$(CC) $(CFLAGS) -c $(source)
	-@$(call mkdir_p,$(libdir))
	-@$(RM) $(call fixpath,$(output))
	ar rcs $(output) $(source_o)
	@echo "Compilo Exitosamente!!!"

clean:
	-$(RM) $(source_o) $(call fixpath,$(output))
