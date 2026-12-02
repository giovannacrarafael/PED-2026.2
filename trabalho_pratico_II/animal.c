#include <stdio.h>
#include <string.h>
#include "animal.h"

/* Leitura simples de dados via terminal, sem deixar caracteres pendentes. */
static int ler_inteiro(const char *mensagem, int *valor) {
    char linha[128], extra;
    printf("%s", mensagem);
    if (!fgets(linha, sizeof(linha), stdin)) return 0;
    return sscanf(linha, " %d %c", valor, &extra) == 1;
}

static int ler_texto(const char *mensagem, char *destino, size_t capacidade) {
    char linha[256];
    printf("%s", mensagem);
    if (!fgets(linha, sizeof(linha), stdin)) return 0;
    linha[strcspn(linha, "\n")] = '\0';
    if (linha[0] == '\0' || strlen(linha) >= capacidade) return 0;
    strcpy(destino, linha);
    return 1;
}

static int ler_dados_animal(Animal *animal) {
    int numero;
    if (!ler_texto("Nome: ", animal->nome, sizeof animal->nome)) return 0;
    if (!ler_inteiro("Especie (0=cao, 1=gato, 2=outra): ", &numero) || numero < 0 || numero > 2) return 0;
    animal->especie = (Especie)numero;
    if (!ler_inteiro("Dia de nascimento: ", &animal->data_nascimento.dia)) return 0;
    if (!ler_inteiro("Mes de nascimento: ", &animal->data_nascimento.mes)) return 0;
    if (!ler_inteiro("Ano de nascimento: ", &animal->data_nascimento.ano)) return 0;
    if (!data_valida(animal->data_nascimento)) return 0;
    if (!ler_inteiro("Sexo (0=macho, 1=femea): ", &numero) || numero < 0 || numero > 1) return 0;
    animal->sexo = (Sexo)numero;
    if (!ler_texto("Cor: ", animal->cor, sizeof animal->cor)) return 0;
    if (!ler_texto("Raca: ", animal->raca, sizeof animal->raca)) return 0;
    if (!ler_inteiro("Porte (0=pequeno, 1=medio, 2=grande): ", &numero) || numero < 0 || numero > 2) return 0;
    animal->porte = (Porte)numero;
    if (!ler_inteiro("Situacao (0=ativo, 1=tratamento, 2=inativo): ", &numero) || numero < 0 || numero > 2) return 0;
    animal->situacao = (Situacao)numero;
    return 1;
}

int busca_por_animal(const Animal animais[], int quantidade, int id) {
    for (int i = 0; i < quantidade; i++)
        if (animais[i].id == id) return i;
    return -1;
}

int cadastro_animal(Animal animais[], int *quantidade) {
    if (!animais || !quantidade || *quantidade < 0 || *quantidade >= MAX_ANIMAIS) return 0;
    Animal novo = {0};
    if (!ler_inteiro("ID do animal: ", &novo.id) || novo.id <= 0) return 0;
    if (busca_por_animal(animais, *quantidade, novo.id) != -1) return 0;
    if (!ler_dados_animal(&novo)) return 0;
    animais[*quantidade] = novo;
    (*quantidade)++;
    return 1;
}

int cadastro_situacao_animal(Animal animais[], int quantidade, int id, Situacao situacao) {
    int pos = busca_por_animal(animais, quantidade, id);
    if (pos == -1 || situacao < ATIVO || situacao > INATIVO) return 0;
    animais[pos].situacao = situacao;
    return 1;
}

int atualizacao_cadastro_animal(Animal animais[], int quantidade, int id) {
    int pos = busca_por_animal(animais, quantidade, id);
    if (pos == -1) return 0;
    Animal atualizado = animais[pos];
    printf("Atualizando animal ID %d (ID preservado)\n", id);
    if (!ler_dados_animal(&atualizado)) return 0;
    animais[pos] = atualizado;
    return 1;
}

int excluir_animal(Animal animais[], int *quantidade, int id) {
    if (!animais || !quantidade) return 0;
    int pos = busca_por_animal(animais, *quantidade, id);
    if (pos == -1) return 0;
    for (int i = pos; i < *quantidade - 1; i++) animais[i] = animais[i + 1];
    (*quantidade)--;
    return 1;
}

void listar_animais(const Animal animais[], int quantidade) {
    for (int i = 0; i < quantidade; i++)
        printf("ID: %d | Nome: %s | Raca: %s\n", animais[i].id, animais[i].nome, animais[i].raca);
}
