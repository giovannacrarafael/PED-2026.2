#include "animal.h"
#include "entrada.h"

#include <stdio.h>

static const char *const ESPECIES[] = {"CANINA", "FELINA", "OUTRA"};
static const char *const SEXOS[] = {"MACHO", "FEMEA"};
static const char *const PORTES[] = {"MINI", "PEQUENO", "MEDIO", "GRANDE"};
static const char *const SITUACOES[] = {"ATIVO", "EM_TRATAMENTO", "INATIVO"};

/* A ordem destes nomes corresponde exatamente ao enum Raca em animal.h. */
static const char *const RACAS[] = {
    "SHIH_TZU", "YORKSHIRE", "POODLE", "MALTES", "LULU_DA_POMERANIA",
    "PINSCHER", "CHIHUAHUA", "PUG", "BULLDOG_FRANCES", "BULLDOG_INGLES",
    "GOLDEN_RETRIEVER", "LABRADOR", "PASTOR_ALEMAO", "ROTTWEILER", "PITBULL",
    "DOBERMAN", "BORDER_COLLIE", "BEAGLE", "DACHSHUND", "BOXER",
    "HUSKY_SIBERIANO", "DALMATA", "SCHNAUZER", "SPITZ_ALEMAO", "COCKER_SPANIEL",
    "CANE_CORSO", "AKITA", "CHOW_CHOW", "SEM_RACA_DEFINIDA_CAO",
    "SIAMES", "PERSA", "MAINE_COON", "RAGDOLL", "SPHYNX", "BENGAL",
    "ANGORA", "BRITISH_SHORTHAIR", "SCOTTISH_FOLD", "ABISSINIO", "BIRMANES",
    "HIMALAIO", "RUSSO_AZUL", "SAVANNAH", "NORUEGUES_DA_FLORESTA",
    "EXOTICO_DE_PELO_CURTO", "SEM_RACA_DEFINIDA_GATO", "OUTRA_ESPECIE_ANIMAL"
};

static int raca_compativel(Especie especie, Raca raca) {
    if (especie == CANINA) return raca >= SHIH_TZU && raca <= SEM_RACA_DEFINIDA_CAO;
    if (especie == FELINA) return raca >= SIAMES && raca <= SEM_RACA_DEFINIDA_GATO;
    return especie == OUTRA && raca == OUTRA_ESPECIE_ANIMAL;
}

static int ler_raca(Especie especie, Raca *raca) {
    int minimo, maximo, valor;
    if (especie == OUTRA) {
        *raca = OUTRA_ESPECIE_ANIMAL;
        return 1;
    }
    minimo = especie == CANINA ? SHIH_TZU : SIAMES;
    maximo = especie == CANINA ? SEM_RACA_DEFINIDA_CAO : SEM_RACA_DEFINIDA_GATO;
    puts("Racas disponiveis:");
    for (int i = minimo; i <= maximo; i++) {
        printf("  %d - %s\n", i, RACAS[i]);
    }
    if (!ler_inteiro("Numero da raca: ", minimo, maximo, &valor)) return 0;
    *raca = (Raca)valor;
    return 1;
}

static int preencher_animal(Animal *animal) {
    int valor;

    if (!ler_texto("Nome: ", animal->nome, sizeof(animal->nome), 1)) return 0;
    puts("Especie: 0-CANINA, 1-FELINA, 2-OUTRA");
    if (!ler_inteiro("Especie: ", CANINA, OUTRA, &valor)) return 0;
    animal->especie = (Especie)valor;
    puts("Data de nascimento:");
    if (!ler_data(&animal->data_nascimento)) return 0;
    puts("Sexo: 0-MACHO, 1-FEMEA");
    if (!ler_inteiro("Sexo: ", MACHO, FEMEA, &valor)) return 0;
    animal->sexo = (Sexo)valor;
    if (!ler_texto("Cor: ", animal->cor, sizeof(animal->cor), 1)) return 0;
    if (!ler_raca(animal->especie, &animal->raca)) return 0;
    puts("Porte: 0-MINI, 1-PEQUENO, 2-MEDIO, 3-GRANDE");
    if (!ler_inteiro("Porte: ", MINI, GRANDE, &valor)) return 0;
    animal->porte = (Porte)valor;
    puts("Situacao: 0-ATIVO, 1-EM_TRATAMENTO, 2-INATIVO");
    if (!ler_inteiro("Situacao: ", ATIVO, INATIVO, &valor)) return 0;
    animal->situacao = (Situacao)valor;
    return 1;
}

int busca_por_animal(Animal animais[], int quantidade, int id) {
    if (animais == NULL || quantidade < 0 || quantidade > MAX_ANIMAIS) return -1;
    for (int i = 0; i < quantidade; i++) {
        if (animais[i].id == id) return i;
    }
    return -1;
}

int cadastro_animal(Animal animais[], int *quantidade) {
    Animal novo = {0};
    if (animais == NULL || quantidade == NULL || *quantidade < 0 || *quantidade >= MAX_ANIMAIS) {
        return 0;
    }
    if (!ler_inteiro("ID do animal: ", 1, 2147483647, &novo.id)) return 0;
    if (busca_por_animal(animais, *quantidade, novo.id) != -1) {
        puts("ID ja cadastrado.");
        return 0;
    }
    if (!preencher_animal(&novo)) return 0;
    animais[*quantidade] = novo;
    (*quantidade)++;
    return 1;
}

int cadastro_situacao_animal(Animal animais[], int quantidade, int id, Situacao situacao) {
    int posicao = busca_por_animal(animais, quantidade, id);
    if (posicao == -1 || situacao < ATIVO || situacao > INATIVO) return 0;
    animais[posicao].situacao = situacao;
    return 1;
}

int atualizacao_cadastro_animal(Animal animais[], int quantidade, int id) {
    int posicao = busca_por_animal(animais, quantidade, id);
    Animal atualizado;
    if (posicao == -1) return 0;
    atualizado = animais[posicao];
    printf("Atualizando o animal ID %d (o ID nao sera alterado).\n", id);
    if (!preencher_animal(&atualizado)) return 0;
    animais[posicao] = atualizado;
    return 1;
}

int excluir_animal(Animal animais[], int *quantidade, int id) {
    int posicao;
    if (animais == NULL || quantidade == NULL || *quantidade < 0 || *quantidade > MAX_ANIMAIS) {
        return 0;
    }
    posicao = busca_por_animal(animais, *quantidade, id);
    if (posicao == -1) return 0;
    for (int i = posicao; i < *quantidade - 1; i++) {
        animais[i] = animais[i + 1];
    }
    (*quantidade)--;
    return 1;
}

const char *nome_situacao_animal(Situacao situacao) {
    if (situacao < ATIVO || situacao > INATIVO) return "DESCONHECIDA";
    return SITUACOES[situacao];
}

void exibir_animal(const Animal *animal) {
    if (animal == NULL) return;
    printf("\nID: %d | Nome: %s\n", animal->id, animal->nome);
    printf("Especie: %s | Sexo: %s\n", ESPECIES[animal->especie], SEXOS[animal->sexo]);
    printf("Nascimento: %02d/%02d/%04d | Cor: %s\n",
           animal->data_nascimento.dia, animal->data_nascimento.mes,
           animal->data_nascimento.ano, animal->cor);
    printf("Raca: %s | Porte: %s | Situacao: %s\n",
           raca_compativel(animal->especie, animal->raca) ? RACAS[animal->raca] : "INVALIDA",
           PORTES[animal->porte], nome_situacao_animal(animal->situacao));
}

void listar_animais(const Animal animais[], int quantidade) {
    if (quantidade == 0) {
        puts("Nenhum animal cadastrado.");
        return;
    }
    for (int i = 0; i < quantidade; i++) exibir_animal(&animais[i]);
}
