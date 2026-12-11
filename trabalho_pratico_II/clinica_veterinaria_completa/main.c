#include <stdio.h>
#include <string.h>

#include "animal.h"
#include "atendimento.h"
#include "entrada.h"
#include "historico.h"

/* O sistema simula um banco de dados APENAS em memoria. */
static Animal animais[MAX_ANIMAIS];
static int quantidade_animais = 0;
static Fila fila_atendimentos;
static NoHistorico *historico = NULL;

static int pedir_id_animal(int *id) {
    return ler_inteiro("ID do animal: ", 1, 2147483647, id);
}

static int pedir_id_atendimento(int *id) {
    return ler_inteiro("ID do atendimento: ", 1, 2147483647, id);
}

static int existe_animal_na_fila(int id_animal) {
    for (int i = 0; i < fila_atendimentos.quantidade; i++) {
        int posicao = (fila_atendimentos.inicio + i) % MAX_FILA;
        if (fila_atendimentos.dados[posicao].id_animal == id_animal) return 1;
    }
    return 0;
}

static int preencher_dados_atendimento(Atendimento *atendimento) {
    if (atendimento == NULL) return 0;
    while (1) {
        if (!ler_texto("CPF do veterinario (11 digitos, sem pontuacao): ",
                       atendimento->cpf_vet, sizeof(atendimento->cpf_vet), 1)) return 0;
        if (cpf_formato_valido(atendimento->cpf_vet)) break;
        puts("CPF invalido: digite exatamente 11 algarismos.");
    }
    if (!ler_texto("Observacao (max. 100 caracteres): ",
                   atendimento->observacao, sizeof(atendimento->observacao), 0)) return 0;
    if (!ler_data_horario(&atendimento->agendamento)) return 0;
    return 1;
}

static void cadastrar_animal(void) {
    if (cadastro_animal(animais, &quantidade_animais)) {
        puts("Animal cadastrado com sucesso!");
    } else {
        puts("Nao foi possivel cadastrar o animal.");
    }
}

static void buscar_animal(void) {
    int id;
    if (!pedir_id_animal(&id)) return;
    int posicao = busca_por_animal(animais, quantidade_animais, id);
    if (posicao < 0) puts("Animal nao encontrado.");
    else exibir_animal(&animais[posicao]);
}

static void atualizar_animal(void) {
    int id;
    if (!pedir_id_animal(&id)) return;
    if (atualizacao_cadastro_animal(animais, quantidade_animais, id))
        puts("Cadastro atualizado.");
    else puts("Atualizacao nao realizada (ID inexistente ou entrada interrompida).");
}

static void alterar_situacao_animal(void) {
    int id, valor;
    if (!pedir_id_animal(&id)) return;
    puts("0-ATIVO | 1-EM_TRATAMENTO | 2-INATIVO");
    if (!ler_inteiro("Nova situacao: ", ATIVO, INATIVO, &valor)) return;
    if (cadastro_situacao_animal(animais, quantidade_animais, id, (Situacao)valor))
        puts("Situacao alterada.");
    else puts("Animal nao encontrado.");
}

static void remover_animal(void) {
    int id;
    if (!pedir_id_animal(&id)) return;
    if (existe_animal_na_fila(id) || existe_animal_historico(historico, id)) {
        puts("Exclusao bloqueada: existem atendimentos vinculados a este animal.");
        puts("Se necessario, altere a situacao do animal para INATIVO.");
        return;
    }
    if (excluir_animal(animais, &quantidade_animais, id))
        puts("Animal excluido.");
    else puts("Animal nao encontrado.");
}

static void agendar_atendimento(void) {
    Atendimento novo = {0};
    int posicao_animal;
    if (fila_atendimentos.quantidade >= MAX_FILA) {
        puts("Fila cheia. Nao e possivel inserir outro atendimento.");
        return;
    }
    if (!pedir_id_atendimento(&novo.id_atendimento)) return;
    if (busca_por_atendimento(&fila_atendimentos, novo.id_atendimento) != -1 ||
        existe_atendimento_historico(historico, novo.id_atendimento)) {
        puts("Este ID de atendimento ja foi utilizado.");
        return;
    }
    if (!pedir_id_animal(&novo.id_animal)) return;
    posicao_animal = busca_por_animal(animais, quantidade_animais, novo.id_animal);
    if (posicao_animal < 0) {
        puts("O animal deve estar cadastrado antes de receber atendimento.");
        return;
    }
    if (animais[posicao_animal].situacao == INATIVO) {
        puts("O cadastro deste animal esta INATIVO.");
        return;
    }
    if (!preencher_dados_atendimento(&novo)) return;
    novo.situacao = AGUARDANDO;
    if (cadastro_atendimento(&fila_atendimentos, novo))
        puts("Atendimento incluido no fim da fila.");
    else puts("Nao foi possivel cadastrar o atendimento.");
}

static void buscar_atendimento(void) {
    int id, posicao;
    if (!pedir_id_atendimento(&id)) return;
    posicao = busca_por_atendimento(&fila_atendimentos, id);
    if (posicao == -1) puts("Atendimento nao encontrado na fila.");
    else exibir_atendimento(&fila_atendimentos.dados[posicao]);
}

static void atualizar_atendimento(void) {
    int id, posicao;
    Atendimento alterado;
    if (!pedir_id_atendimento(&id)) return;
    posicao = busca_por_atendimento(&fila_atendimentos, id);
    if (posicao == -1) {
        puts("Atendimento nao encontrado na fila.");
        return;
    }
    alterado = fila_atendimentos.dados[posicao];
    puts("O ID do atendimento e do animal serao mantidos.");
    if (!preencher_dados_atendimento(&alterado)) return;
    if (atualizacao_cadastro_atendimento(&fila_atendimentos, id, alterado))
        puts("Atendimento atualizado.");
    else puts("Nao foi possivel atualizar o atendimento.");
}

/* Grava o registro no historico e remove-o da fila, preservando seu rastreamento. */
static int encerrar_por_id(int id, SituacaoAtendimento situacao) {
    int posicao = busca_por_atendimento(&fila_atendimentos, id);
    Atendimento registro;
    if (posicao < 0 || (situacao != REALIZADO && situacao != CANCELADO)) return 0;

    registro = fila_atendimentos.dados[posicao];
    registro.situacao = situacao;

    /* Registrar primeiro evita perder dados se malloc falhar. */
    if (!registrar_historico(&historico, registro)) return 0;
    if (!cadastro_situacao_atendimento(&fila_atendimentos, id, situacao) ||
        !excluir_atendimento(&fila_atendimentos, id)) {
        /* Nao e esperado: ID ja foi encontrado e a fila nao mudou entre operacoes. */
        puts("Erro interno ao remover atendimento da fila.");
        return 0;
    }
    return 1;
}

static void mudar_situacao_atendimento(void) {
    int id, valor;
    if (!pedir_id_atendimento(&id)) return;
    puts("1-REALIZADO | 2-CANCELADO");
    if (!ler_inteiro("Nova situacao: ", REALIZADO, CANCELADO, &valor)) return;
    if (encerrar_por_id(id, (SituacaoAtendimento)valor))
        puts("Situacao atualizada; registro movido para o historico.");
    else puts("Nao foi possivel alterar o atendimento.");
}

static void cancelar_atendimento(void) {
    int id;
    if (!pedir_id_atendimento(&id)) return;
    if (encerrar_por_id(id, CANCELADO))
        puts("Atendimento cancelado, removido da fila e preservado no historico.");
    else puts("Nao foi possivel cancelar o atendimento.");
}

static void chamar_proximo(void) {
    Atendimento proximo, removido;
    if (fila_atendimentos.quantidade == 0) {
        puts("Fila vazia.");
        return;
    }
    proximo = fila_atendimentos.dados[fila_atendimentos.inicio];
    proximo.situacao = REALIZADO;
    if (!registrar_historico(&historico, proximo)) {
        puts("Erro de memoria: atendimento permaneceu na fila.");
        return;
    }
    if (chamar_proximo_atendimento(&fila_atendimentos, &removido)) {
        printf("Atendimento #%d concluido para animal ID %d.\n",
               removido.id_atendimento, removido.id_animal);
    } else {
        puts("Falha inesperada ao chamar o proximo animal.");
    }
}

static void ver_historico(void) {
    int id;
    if (!pedir_id_animal(&id)) return;
    int posicao = busca_por_animal(animais, quantidade_animais, id);
    if (posicao < 0) {
        puts("Animal nao encontrado.");
        return;
    }
    printf("Animal: %s\n", animais[posicao].nome);
    consultar_historico(historico, id);
}

static void mostrar_menu(void) { // existe uma camada de interface do usuário
    puts("\n========== CLINICA VETERINARIA ==========");
    puts(" 1 - Cadastrar animal");
    puts(" 2 - Listar animais");
    puts(" 3 - Buscar animal por ID");
    puts(" 4 - Atualizar dados de um animal");
    puts(" 5 - Alterar situacao do animal");
    puts(" 6 - Excluir animal");
    puts(" 7 - Agendar atendimento (entrar na fila)");
    puts(" 8 - Listar fila de atendimentos");
    puts(" 9 - Buscar atendimento por ID");
    puts("10 - Atualizar dados de um atendimento");
    puts("11 - Registrar situacao do atendimento (realizado/cancelado)");
    puts("12 - Excluir/cancelar atendimento da fila");
    puts("13 - Chamar e concluir proximo atendimento (FIFO)");
    puts("14 - Consultar historico de um animal");
    puts(" 0 - Sair");
}

int main(void) {
    int opcao;
    inicializar_fila(&fila_atendimentos);

    while (1) {
        mostrar_menu();
        if (!ler_inteiro("Escolha uma opcao: ", 0, 14, &opcao)) break;
        switch (opcao) {
            case 1:  cadastrar_animal(); break;
            case 2:  listar_animais(animais, quantidade_animais); break;
            case 3:  buscar_animal(); break;
            case 4:  atualizar_animal(); break;
            case 5:  alterar_situacao_animal(); break;
            case 6:  remover_animal(); break;
            case 7:  agendar_atendimento(); break;
            case 8:  listar_fila(&fila_atendimentos); break;
            case 9:  buscar_atendimento(); break;
            case 10: atualizar_atendimento(); break;
            case 11: mudar_situacao_atendimento(); break;
            case 12: cancelar_atendimento(); break;
            case 13: chamar_proximo(); break;
            case 14: ver_historico(); break;
            case 0:
                liberar_historico(&historico);
                puts("Programa encerrado. Dados em memoria foram descartados.");
                return 0;
        }
    }
    liberar_historico(&historico);
    puts("Entrada encerrada. Dados em memoria foram descartados.");
    return 0;
}


/* TIVE QUE USAR O COMANDO gcc -std=c11 -Wall -Wextra main.c animal.c atendimento.c historico.c datahora.c entrada.c -o clinica.exe PARA COMPILAR TODOS OS ARQUIVOS .C*/