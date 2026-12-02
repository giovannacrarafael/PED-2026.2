#include <stdio.h>
#include <stdlib.h>
#include "historico.h"

int registrar_historico(NoHistorico **inicio, Atendimento atendimento) {
    if (!inicio) return 0;
    NoHistorico *novo = malloc(sizeof *novo);
    if (!novo) return 0;
    novo->dados = atendimento;
    novo->proximo = NULL;
    if (*inicio == NULL) {
        *inicio = novo;
    } else {
        NoHistorico *atual = *inicio;
        while (atual->proximo) atual = atual->proximo;
        atual->proximo = novo;
    }
    return 1;
}

void consultar_historico(const NoHistorico *inicio, int id_animal) {
    int encontrados = 0;
    for (const NoHistorico *atual = inicio; atual; atual = atual->proximo) {
        if (atual->dados.id_animal != id_animal) continue;
        const Atendimento *a = &atual->dados;
        printf("Atendimento %d | %02d/%02d/%04d %02d:%02d | Procedimento: %s | Diagnostico: %s\n",
               a->id_atendimento, a->agendamento.data.dia, a->agendamento.data.mes,
               a->agendamento.data.ano, a->agendamento.horario.hora,
               a->agendamento.horario.minuto, a->procedimento, a->diagnostico);
        encontrados++;
    }
    if (!encontrados) printf("Nenhum atendimento registrado para o animal %d.\n", id_animal);
}

void liberar_historico(NoHistorico **inicio) {
    if (!inicio) return;
    NoHistorico *atual = *inicio;
    while (atual) {
        NoHistorico *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    *inicio = NULL;
}
