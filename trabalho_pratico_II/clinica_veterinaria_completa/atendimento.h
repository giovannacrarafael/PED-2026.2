#ifndef ATENDIMENTO_H
#define ATENDIMENTO_H

#include "datahora.h"

#define MAX_FILA 100 // quantidade reservada de atendimentos por dia

typedef enum SituacaoAtendimento {
    AGUARDANDO, // acrescentado pelo ChatGPT para auxiliar na programação .c
    REALIZADO,
    CANCELADO
} SituacaoAtendimento;

typedef struct Atendimento {
    int id_atendimento;
    char cpf_vet[14]; // CPF com 14 digitos + terminador nulo
    int id_animal; // só o ID do animal já basta, pois as informações de cadastro estarão guardadas em Animal
    char observacao[101]; // para incluir o 0/
    DataHorario agendamento;
    SituacaoAtendimento situacao;
} Atendimento;

typedef struct Fila { // FIFO: ordem de atendimento com fila em círculo
    Atendimento dados[MAX_FILA]; // pega os dados de id do atendimento e do animal
    int inicio; // estabelece o início da fila, o primeiro a ser removido
    int fim; // estabelece o fim da fila, onde será inserido o próximo valor
    int quantidade; // número de atendimentos na fila
} Fila;

void inicializar_fila(Fila *fila); 
/*essa função é necessária para preparar a fila para os dados, deixando os valores de início, de fim e de quantidade corretos. 
se não fizer isso, a fila não se inicia automaticamente do zero, provocando erros no cadastro de dados.
criar uma função fila ajuda a repeti-la em outros locais de código, facilitando a manutenção.
A FILA PRECISA SER INICIADA ANTES DA PRIMEIRA OPERAÇÃO NA FILA, E NÃO ANTES DE CADA CADASTRO!!!
*/
int cadastro_atendimento(Fila *fila, Atendimento atendimento);
int busca_por_atendimento(const Fila *fila, int id_atendimento); //const é de constante, já que não pode modificar a fila em uma busca simples de dados
int cadastro_situacao_atendimento(Fila *fila, int id_atendimento, SituacaoAtendimento situacao);
int atualizacao_cadastro_atendimento(Fila *fila, int id_atendimento, Atendimento novos_dados);
int excluir_atendimento(Fila *fila, int id_atendimento);

/* Todas as demais funções são do tipo int porque retornam ou 0, para falha, ou 1, para sucesso. */

// Operacoes complementares da fila - sugestão e implementação do ChatGPT
int chamar_proximo_atendimento(Fila *fila, Atendimento *atendimento);
void listar_fila(const Fila *fila);
void exibir_atendimento(const Atendimento *atendimento);

#endif