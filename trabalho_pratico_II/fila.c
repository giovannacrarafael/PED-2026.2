#include <stdio.h>
#include "fila.h"

void inicializar_fila(Fila *fila) {
    fila->inicio = 0;
    fila->fim = 0;
    fila->quantidade = 0;
}

int busca_por_atendimento(const Fila *fila, int id_atendimento) {
    if (!fila) return -1;
    for (int i = 0; i < fila->quantidade; i++) {
        int pos = (fila->inicio + i) % MAX_FILA;
        if (fila->dados[pos].id_atendimento == id_atendimento) return pos;
    }
    return -1;
}

int cadastro_atendimento(Fila *fila, Atendimento atendimento) {
    if (!fila || fila->quantidade == MAX_FILA || atendimento.id_atendimento <= 0 ||
        atendimento.id_animal <= 0 || !data_hora_valida(atendimento.agendamento) ||
        busca_por_atendimento(fila, atendimento.id_atendimento) != -1) return 0;
    fila->dados[fila->fim] = atendimento;
    fila->fim = (fila->fim + 1) % MAX_FILA;
    fila->quantidade++;
    return 1;
}

int cadastro_situacao_atendimento(Fila *fila, int id_atendimento, SituacaoAtendimento situacao) {
    int pos = busca_por_atendimento(fila, id_atendimento);
    if (pos == -1 || situacao < AGUARDANDO || situacao > CANCELADO) return 0;
    fila->dados[pos].situacao = situacao;
    return 1;
}

int atualizacao_cadastro_atendimento(Fila *fila, int id_atendimento, Atendimento novos_dados) {
    int pos = busca_por_atendimento(fila, id_atendimento);
    if (pos == -1 || novos_dados.id_atendimento != id_atendimento ||
        novos_dados.id_animal <= 0 || !data_hora_valida(novos_dados.agendamento)) return 0;
    fila->dados[pos] = novos_dados;
    return 1;
}

int excluir_atendimento(Fila *fila, int id_atendimento) {
    int pos = busca_por_atendimento(fila, id_atendimento);
    if (pos == -1) return 0;
    int deslocamento = (pos - fila->inicio + MAX_FILA) % MAX_FILA;
    for (int i = deslocamento; i < fila->quantidade - 1; i++) {
        int destino = (fila->inicio + i) % MAX_FILA;
        int origem = (fila->inicio + i + 1) % MAX_FILA;
        fila->dados[destino] = fila->dados[origem];
    }
    fila->quantidade--;
    fila->fim = (fila->inicio + fila->quantidade) % MAX_FILA;
    return 1;
}

int chamar_proximo_atendimento(Fila *fila, Atendimento *atendimento) {
    if (!fila || !atendimento || fila->quantidade == 0) return 0;
    *atendimento = fila->dados[fila->inicio];
    fila->inicio = (fila->inicio + 1) % MAX_FILA;
    fila->quantidade--;
    fila->fim = (fila->inicio + fila->quantidade) % MAX_FILA;
    return 1;
}

void listar_fila(const Fila *fila) {
    if (!fila) return;
    for (int i = 0; i < fila->quantidade; i++) {
        int pos = (fila->inicio + i) % MAX_FILA;
        printf("Atendimento %d | Animal %d | Situacao %d\n",
               fila->dados[pos].id_atendimento, fila->dados[pos].id_animal,
               fila->dados[pos].situacao);
    }
}
