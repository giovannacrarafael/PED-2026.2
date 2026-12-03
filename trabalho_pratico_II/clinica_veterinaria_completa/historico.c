#include "historico.h"

#include <stdio.h>
#include <stdlib.h>

/* Insere no inicio da lista encadeada. A lista guarda os atendimentos encerrados. */
int registrar_historico(NoHistorico **inicio, Atendimento atendimento) {
    NoHistorico *novo;
    if (inicio == NULL || (atendimento.situacao != REALIZADO &&
                          atendimento.situacao != CANCELADO)) return 0;
    if (existe_atendimento_historico(*inicio, atendimento.id_atendimento)) return 0;
    novo = malloc(sizeof(*novo));
    if (novo == NULL) return 0;
    novo->dados = atendimento;
    novo->proximo = *inicio;
    *inicio = novo;
    return 1;
}

int existe_atendimento_historico(const NoHistorico *inicio, int id_atendimento) {
    for (const NoHistorico *atual = inicio; atual != NULL; atual = atual->proximo) {
        if (atual->dados.id_atendimento == id_atendimento) return 1;
    }
    return 0;
}

int existe_animal_historico(const NoHistorico *inicio, int id_animal) {
    for (const NoHistorico *atual = inicio; atual != NULL; atual = atual->proximo) {
        if (atual->dados.id_animal == id_animal) return 1;
    }
    return 0;
}

/* Historico e uma consulta derivada dos registros realizados/cancelados. */
void consultar_historico(const NoHistorico *inicio, int id_animal) {
    int encontrados = 0;
    printf("\n=== Historico do animal ID %d ===\n", id_animal);
    for (const NoHistorico *atual = inicio; atual != NULL; atual = atual->proximo) {
        if (atual->dados.id_animal == id_animal) {
            printf("\nRegistro %d:\n", ++encontrados);
            exibir_atendimento(&atual->dados);
        }
    }
    if (encontrados == 0) puts("Nenhum atendimento finalizado encontrado.");
}

// puts() serve para imprimir strings na tela, semelhante ao printf. adiciona \0 automaticamente ao final da string, mas não exibe variáveis formatadas, tipo %d, %s, %f.

void liberar_historico(NoHistorico **inicio) {
    if (inicio == NULL) return;
    while (*inicio != NULL) {
        NoHistorico *antigo = *inicio;
        *inicio = antigo->proximo;
        free(antigo);
    }
} // histórico tem alocação dinâmica, então libera a memória ao final


