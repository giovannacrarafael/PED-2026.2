#include <stdio.h>
#include <string.h>
#include "animal.h"
#include "fila.h"
#include "historico.h"

int main(void) {
    Animal animais[MAX_ANIMAIS] = {0};
    int quantidade_animais = 1;
    animais[0] = (Animal){.id=101, .nome="Rex", .especie=CACHORRO,
        .data_nascimento={15,8,2020}, .sexo=MACHO, .cor="Marrom",
        .raca="Labrador", .porte=GRANDE, .situacao=ATIVO};

    Fila fila;
    inicializar_fila(&fila);
    NoHistorico *historico = NULL;

    Atendimento a1 = {.id_atendimento=1, .id_animal=101,
        .agendamento={{2,12,2026},{14,30}}, .situacao=AGUARDANDO,
        .procedimento="Consulta de rotina", .diagnostico="Pendente"};
    Atendimento a2 = {.id_atendimento=2, .id_animal=101,
        .agendamento={{3,12,2026},{9,0}}, .situacao=AGUARDANDO,
        .procedimento="Vacina", .diagnostico="Pendente"};

    if (!cadastro_atendimento(&fila, a1) || !cadastro_atendimento(&fila, a2)) {
        puts("Falha ao cadastrar atendimento.");
        return 1;
    }

    puts("ANIMAIS:");
    listar_animais(animais, quantidade_animais);
    puts("\nFILA INICIAL:");
    listar_fila(&fila);

    Atendimento chamado;
    if (chamar_proximo_atendimento(&fila, &chamado)) {
        chamado.situacao = FINALIZADO;
        strcpy(chamado.diagnostico, "Animal saudavel");
        if (!registrar_historico(&historico, chamado)) {
            puts("Falha ao arquivar historico!");
        }
    }

    puts("\nFILA APOS ATENDIMENTO:");
    listar_fila(&fila);
    puts("\nHISTORICO DO REX:");
    consultar_historico(historico, 101);

    liberar_historico(&historico);
    return 0;
}
