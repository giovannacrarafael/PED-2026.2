#include "entrada.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h> // define os valores mínimos e máximos que os tipos inteiros podem armazenar.
//se o usuário digitar, por exemplo, 999999999999, ultrapassa o limite de números inteiros disponível no limits.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_ENTRADA 512

// entrada.c recebe e valida os dados digitados pelo usuário no terminal, para não precisar repetir em cada .c

/* fgets evita problemas comuns de scanf, como deixar '\n' no buffer. */
static int obter_linha(char linha[], size_t capacidade) {
    size_t tamanho;
    int caractere;

    if (fgets(linha, (int)capacidade, stdin) == NULL) {
        return 0;
    }
    tamanho = strlen(linha);
    if (tamanho > 0 && linha[tamanho - 1] == '\n') {
        linha[tamanho - 1] = '\0';
    } else {
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
            /* descarta restante da linha excessivamente longa */
        }
        if (tamanho == capacidade - 1) {
            puts("Entrada muito longa. Tente novamente.");
            return -1;
        }
    }
    return 1;
}

int ler_inteiro(const char *mensagem, int minimo, int maximo, int *resultado) {
    char linha[TAMANHO_ENTRADA];
    char *fim;
    long valor;

    if (resultado == NULL || minimo > maximo) return 0;

    while (1) {
        printf("%s", mensagem);
        fflush(stdout);
        int leitura = obter_linha(linha, sizeof(linha));
        if (leitura == 0) return 0;
        if (leitura < 0) continue;

        errno = 0;
        valor = strtol(linha, &fim, 10);
        while (isspace((unsigned char)*fim)) fim++;
        if (linha == fim || *fim != '\0' || errno == ERANGE ||
            valor < minimo || valor > maximo || valor < INT_MIN || valor > INT_MAX) {
            printf("Valor invalido. Digite um inteiro entre %d e %d.\n", minimo, maximo);
            continue;
        }
        *resultado = (int)valor;
        return 1;
    }
}

int ler_texto(const char *mensagem, char *destino, size_t capacidade, int obrigatorio) {
    char linha[TAMANHO_ENTRADA];
    size_t tamanho;

    if (destino == NULL || capacidade < 2) return 0;
    while (1) {
        printf("%s", mensagem);
        fflush(stdout);
        int leitura = obter_linha(linha, sizeof(linha));
        if (leitura == 0) return 0;
        if (leitura < 0) continue;

        tamanho = strlen(linha);
        if (obrigatorio && tamanho == 0) {
            puts("Este campo nao pode ficar vazio.");
            continue;
        }
        if (tamanho >= capacidade) {
            printf("Texto muito longo. Limite: %zu caracteres.\n", capacidade - 1);
            continue;
        }
        memcpy(destino, linha, tamanho + 1);
        return 1;
    }
}

int cpf_formato_valido(const char *cpf) {
    if (cpf == NULL || strlen(cpf) != 14) return 0; // alterei de 11 para 14, devido aos dígitos
    for (int i = 0; i < 14; i++) {
        if (!isdigit((unsigned char)cpf[i])) return 0;
    }
    /* Verifica somente formato, nao digitos verificadores. */
    return 1;
}
