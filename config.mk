
CC     = gcc
CFLAGS = -Wall -Werror -std=c99 -O2

ifeq ($(OS),Windows_NT)
    EXE     = .exe
    fixpath = $(subst /,\,$1)
    mkdir_p = if not exist $(subst /,\,$1) mkdir $(subst /,\,$1)
    RM      = del /Q /F
else
    EXE     =
    fixpath = $1
    mkdir_p = mkdir -p $1
    RM      = rm -f
endif
