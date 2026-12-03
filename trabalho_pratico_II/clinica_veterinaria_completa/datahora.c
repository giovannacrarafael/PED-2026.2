#include "datahora.h"
#include "entrada.h"

#include <stdio.h>

//as validações de data e horário estão neste arquivo criado pelo Chat-GPT. 
//Na versão antiga do header, essas funções não tinham sido previstas, mas foram aceitas como sugestão, devido à validação dos dados.

static int bissexto(int ano) {
    return (ano % 400 == 0) || (ano % 4 == 0 && ano % 100 != 0);
}

int data_valida(Data data) {
    const int dias_mes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int limite;
    if (data.ano < 1 || data.ano > 9999 || data.mes < 1 || data.mes > 12) {
        return 0;
    }
    limite = dias_mes[data.mes];
    if (data.mes == 2 && bissexto(data.ano)) limite++;
    return data.dia >= 1 && data.dia <= limite;
}

int hora_valida(Hora hora) {
    return hora.hora >= 0 && hora.hora <= 23 &&
           hora.minuto >= 0 && hora.minuto <= 59;
}

int data_horario_valido(DataHorario data_horario) {
    return data_valida(data_horario.data) && hora_valida(data_horario.horario);
}

int ler_data(Data *data) {
    if (data == NULL) return 0;
    while (1) {
        if (!ler_inteiro("Dia: ", 1, 31, &data->dia) ||
            !ler_inteiro("Mes: ", 1, 12, &data->mes) ||
            !ler_inteiro("Ano: ", 1, 9999, &data->ano)) return 0;
        if (data_valida(*data)) return 1;
        puts("Data inexistente (ex.: 31/02). Tente novamente.");
    }
}

int ler_data_horario(DataHorario *data_horario) {
    if (data_horario == NULL) return 0;
    puts("Data:");
    if (!ler_data(&data_horario->data)) return 0;
    puts("Horario:");
    if (!ler_inteiro("Hora (0 a 23): ", 0, 23, &data_horario->horario.hora) ||
        !ler_inteiro("Minuto (0 a 59): ", 0, 59, &data_horario->horario.minuto)) return 0;
    return 1;
}
