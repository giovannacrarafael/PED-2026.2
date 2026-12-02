CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
ARQUIVOS = main.c animal.c atendimento.c datahora.c historico.c entrada.c

all: clinica

clinica: $(ARQUIVOS) animal.h atendimento.h datahora.h historico.h entrada.h
	$(CC) $(CFLAGS) $(ARQUIVOS) -o clinica

clean:
	rm -f clinica testes/teste_estruturas

.PHONY: all clean
