#include "data_hora.h"

static int bissexto(int ano) {
    return ano % 400 == 0 || (ano % 4 == 0 && ano % 100 != 0);
}

int data_valida(Data data) {
    const int dias_por_mes[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (data.ano < 1 || data.mes < 1 || data.mes > 12) return 0;
    int limite = dias_por_mes[data.mes];
    if (data.mes == 2 && bissexto(data.ano)) limite = 29;
    return data.dia >= 1 && data.dia <= limite;
}

int horario_valido(Horario horario) {
    return horario.hora >= 0 && horario.hora <= 23 &&
           horario.minuto >= 0 && horario.minuto <= 59;
}

int data_hora_valida(DataHora data_hora) {
    return data_valida(data_hora.data) && horario_valido(data_hora.horario);
}
