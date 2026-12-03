#include "atendimento.h"
#include "entrada.h"

#include <stdio.h>

void inicializar_fila(Fila *fila) { //tem que iniciar a fila primeiro
    if (fila == NULL) return;
    fila->inicio = 0;
    fila->fim = 0;
    fila->quantidade = 0;
}

static int atendimento_valido(const Atendimento *atendimento) {
    return atendimento != NULL &&
           atendimento->id_atendimento > 0 && atendimento->id_animal > 0 &&
           cpf_formato_valido(atendimento->cpf_vet) &&
           data_horario_valido(atendimento->agendamento);
}

/* Busca retorna o indice FISICO no array circular; -1 significa nao encontrado. */
int busca_por_atendimento(const Fila *fila, int id_atendimento) {
    if (fila == NULL || fila->quantidade < 0 || fila->quantidade > MAX_FILA) return -1;
    for (int i = 0; i < fila->quantidade; i++) {
        int posicao = (fila->inicio + i) % MAX_FILA;
        if (fila->dados[posicao].id_atendimento == id_atendimento) return posicao;
    }
    return -1;
}

int cadastro_atendimento(Fila *fila, Atendimento atendimento) {
    if (fila == NULL || fila->quantidade < 0 || fila->quantidade >= MAX_FILA ||
        !atendimento_valido(&atendimento) || atendimento.situacao != AGUARDANDO ||
        busca_por_atendimento(fila, atendimento.id_atendimento) != -1) {
        return 0;
    }
    fila->dados[fila->fim] = atendimento;
    fila->fim = (fila->fim + 1) % MAX_FILA;
    fila->quantidade++;
    return 1;
}

int cadastro_situacao_atendimento(Fila *fila, int id_atendimento,
                                  SituacaoAtendimento situacao) {
    int posicao = busca_por_atendimento(fila, id_atendimento);
    if (posicao == -1 || situacao < AGUARDANDO || situacao > CANCELADO) return 0;
    fila->dados[posicao].situacao = situacao;
    return 1;
}

int atualizacao_cadastro_atendimento(Fila *fila, int id_atendimento,
                                     Atendimento novos_dados) {
    int posicao = busca_por_atendimento(fila, id_atendimento);
    if (posicao == -1 || novos_dados.id_atendimento != id_atendimento ||
        !atendimento_valido(&novos_dados) || novos_dados.situacao != AGUARDANDO) {
        return 0;
    }
    fila->dados[posicao] = novos_dados;
    return 1;
}

/* Remove qualquer ID, inclusive no meio da fila, mantendo a ordem FIFO. */
int excluir_atendimento(Fila *fila, int id_atendimento) {
    int posicao, deslocamento;
    if (fila == NULL) return 0;
    posicao = busca_por_atendimento(fila, id_atendimento);
    if (posicao == -1) return 0;
    deslocamento = (posicao - fila->inicio + MAX_FILA) % MAX_FILA;

    for (int i = deslocamento; i < fila->quantidade - 1; i++) {
        int destino = (fila->inicio + i) % MAX_FILA;
        int origem = (fila->inicio + i + 1) % MAX_FILA;
        fila->dados[destino] = fila->dados[origem];
    }
    fila->quantidade--;
    fila->fim = (fila->inicio + fila->quantidade) % MAX_FILA;
    if (fila->quantidade == 0) inicializar_fila(fila);
    return 1;
}

/* Retira o PRIMEIRO, sem deslocar registros: O(1). */
int chamar_proximo_atendimento(Fila *fila, Atendimento *atendimento) {
    if (fila == NULL || atendimento == NULL || fila->quantidade <= 0) return 0;
    *atendimento = fila->dados[fila->inicio];
    atendimento->situacao = REALIZADO;
    fila->inicio = (fila->inicio + 1) % MAX_FILA;
    fila->quantidade--;
    if (fila->quantidade == 0) inicializar_fila(fila);
    return 1;
}

void exibir_atendimento(const Atendimento *atendimento) {
    const char *situacoes[] = {"AGUARDANDO", "REALIZADO", "CANCELADO"};
    if (atendimento == NULL) return;
    printf("Atendimento #%d | Animal ID %d | Vet. CPF %s\n",
           atendimento->id_atendimento, atendimento->id_animal,
           atendimento->cpf_vet);
    printf("Data/hora: %02d/%02d/%04d %02d:%02d | Situacao: %s\n",
           atendimento->agendamento.data.dia,
           atendimento->agendamento.data.mes,
           atendimento->agendamento.data.ano,
           atendimento->agendamento.horario.hora,
           atendimento->agendamento.horario.minuto,
           atendimento->situacao >= AGUARDANDO && atendimento->situacao <= CANCELADO
               ? situacoes[atendimento->situacao] : "DESCONHECIDA");
    printf("Observacao: %s\n", atendimento->observacao);
}

void listar_fila(const Fila *fila) {
    if (fila == NULL || fila->quantidade == 0) {
        puts("Nao ha atendimentos aguardando.");
        return;
    }
    for (int i = 0; i < fila->quantidade; i++) {
        int posicao = (fila->inicio + i) % MAX_FILA;
        printf("\nPosicao %d na fila:\n", i + 1);
        exibir_atendimento(&fila->dados[posicao]);
    }
}
