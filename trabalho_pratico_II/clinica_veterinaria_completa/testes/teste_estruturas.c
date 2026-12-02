#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../animal.h"
#include "../atendimento.h"
#include "../historico.h"

static Atendimento criar_atendimento(int id, int id_animal) {
    Atendimento a = {0};
    a.id_atendimento = id;
    a.id_animal = id_animal;
    strcpy(a.cpf_vet, "01234567890");
    strcpy(a.observacao, "Rotina");
    a.agendamento = (DataHorario){{1, 12, 2026}, {14, 30}};
    a.situacao = AGUARDANDO;
    return a;
}

int main(void) {
    assert(data_valida((Data){29,2,2024}));
    assert(!data_valida((Data){29,2,2025}));
    assert(!data_valida((Data){31,4,2026}));
    assert(hora_valida((Hora){23,59}));
    assert(!hora_valida((Hora){24,0}));

    Animal animais[MAX_ANIMAIS] = {{.id = 11, .situacao = ATIVO}, {.id = 12}};
    int qtd_animais = 2;
    assert(busca_por_animal(animais, qtd_animais, 12) == 1);
    assert(cadastro_situacao_animal(animais, qtd_animais, 12, INATIVO));
    assert(animais[1].situacao == INATIVO);
    assert(excluir_animal(animais, &qtd_animais, 11));
    assert(qtd_animais == 1 && animais[0].id == 12);

    Fila f;
    inicializar_fila(&f);
    assert(f.inicio == 0 && f.fim == 0 && f.quantidade == 0);
    for (int i=0; i<MAX_FILA; i++) assert(cadastro_atendimento(&f, criar_atendimento(100+i, 7)));
    assert(!cadastro_atendimento(&f, criar_atendimento(999, 7)));
    assert(busca_por_atendimento(&f, 105) == 5);
    for (int i=0; i<80; i++) {
        Atendimento removido;
        assert(chamar_proximo_atendimento(&f, &removido));
        assert(removido.id_atendimento == 100 + i && removido.situacao == REALIZADO);
    }
    for (int i=0; i<80; i++) assert(cadastro_atendimento(&f, criar_atendimento(200+i, 7)));
    assert(f.quantidade == MAX_FILA);
    assert(f.inicio == 80 && f.fim == 80);
    assert(busca_por_atendimento(&f, 220) == 20);
    assert(excluir_atendimento(&f, 220));
    assert(busca_por_atendimento(&f, 220) == -1);
    assert(f.quantidade == 99);
    Atendimento alterado = criar_atendimento(250, 7);
    strcpy(alterado.observacao, "Exame clinico");
    assert(atualizacao_cadastro_atendimento(&f, 250, alterado));
    assert(strcmp(f.dados[busca_por_atendimento(&f, 250)].observacao, "Exame clinico") == 0);
    assert(cadastro_situacao_atendimento(&f, 250, REALIZADO));
    assert(f.dados[busca_por_atendimento(&f, 250)].situacao == REALIZADO);

    NoHistorico *lista = NULL;
    Atendimento encerrado = criar_atendimento(250, 7);
    encerrado.situacao = REALIZADO;
    assert(registrar_historico(&lista, encerrado));
    assert(!registrar_historico(&lista, encerrado));
    assert(existe_atendimento_historico(lista, 250));
    assert(existe_animal_historico(lista, 7));
    assert(!existe_animal_historico(lista, 999));
    liberar_historico(&lista);
    assert(lista == NULL);

    puts("TODOS OS TESTES PASSARAM!");
    return 0;
}
