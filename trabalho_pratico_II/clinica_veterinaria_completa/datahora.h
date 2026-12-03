#ifndef DATAHORA_H
#define DATAHORA_H

/* Foi criado um header específico para data e hora, pois assim vários outros podem somente chamar este header, 
não precisando repetir as structs em todos os headers.*/

typedef struct Data {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct Hora {
    int hora;
    int minuto;
} Hora;

typedef struct DataHorario {
    Data data;
    Hora horario;
} DataHorario;

//funções acrescentadas pelo Chat-GPT para trabalhar com o header datahora.

int data_valida(Data data);
int hora_valida(Hora hora);
int data_horario_valido(DataHorario data_horario);
int ler_data(Data *data);
int ler_data_horario(DataHorario *data_horario);

//tais funções ajudam a validar os dados, evitando erros.

#endif