#ifndef ENTRADA_H
#define ENTRADA_H

#include <stddef.h>

/* Retornam 1 quando a leitura foi bem-sucedida e 0 ao chegar ao fim da entrada. */
int ler_inteiro(const char *mensagem, int minimo, int maximo, int *resultado);
int ler_texto(const char *mensagem, char *destino, size_t capacidade, int obrigatorio);
int cpf_formato_valido(const char *cpf);

#endif
