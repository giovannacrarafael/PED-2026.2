#ifndef ENTRADA_H
#define ENTRADA_H
// header incluído pelo Chat-GPT para auxiliar na entrada dos dados pelo usuário.

#include <stddef.h> // fornece definições de tipos e constantes utilizados principalmente para trabalhar com memória, tamanhos de objetos e ponteiros.

/* Retornam 1 quando a leitura foi bem-sucedida e 0 ao chegar ao fim da entrada. */
int ler_inteiro(const char *mensagem, int minimo, int maximo, int *resultado);
int ler_texto(const char *mensagem, char *destino, size_t capacidade, int obrigatorio); // size_t é utilizado especificamente para tamanhos e quantidades de bytes; não permite números negativos
int cpf_formato_valido(const char *cpf);

#endif
