# Clínica Veterinária — Simulação de banco de dados em C

Este projeto foi implementado **a partir dos quatro arquivos `.h` enviados**:
`animal.h`, `atendimento.h`, `datahora.h` e `historico.h`.

É uma **simulação em memória**, sem MySQL, SQLite nem persistência em arquivo.
Ao sair, os cadastros, a fila e o histórico são descartados.

## 1. Arquivos e responsabilidades

| Arquivo | Responsabilidade |
| --- | --- |
| `animal.h` / `animal.c` | `struct Animal`, enums, cadastro, busca, atualização, mudança de situação, exclusão e listagem. |
| `atendimento.h` / `atendimento.c` | `struct Atendimento`, fila circular, busca, cadastro, atualização, encerramento e exclusão por ID. |
| `datahora.h` / `datahora.c` | Datas, horários, leitura e validação de datas (inclusive anos bissextos). |
| `historico.h` / `historico.c` | Lista encadeada de atendimentos encerrados, consulta por ID do animal e liberação de memória. |
| `entrada.h` / `entrada.c` | Leitura de inteiros/textos pelo terminal, para evitar problemas comuns de `scanf`. |
| `main.c` | Menu interativo que integra os módulos. |
| `testes/teste_estruturas.c` | Testes com `assert` de cadastro, fila circular, exclusão, histórico e validação de datas. |
| `testes/roteiro_demo.txt` | Sequência de entradas para testar o menu automaticamente. |
| `originais/` | **Cópias sem alterações dos quatro headers enviados.** |

## 2. Mudanças necessárias nos headers

Os arquivos originais foram preservados em `originais/`. Os headers na raiz contêm as seguintes adaptações:

- `animal.h`: acrescentado `MAX_ANIMAIS = 100` e protótipos de listagem e exibição.
- `atendimento.h`:
  - adicionado `AGUARDANDO` a `SituacaoAtendimento`: itens na fila ainda não foram realizados;
  - `int cpf_vet` alterado para `char cpf_vet[12]`: um CPF tem 11 algarismos e pode começar com zero; **não cabe garantidamente em `int`**;
  - `cadastro_situacao_atendimento(..., Atendimento situacao)` alterado para `cadastro_situacao_atendimento(..., SituacaoAtendimento situacao)`, porque a função muda apenas o estado, não o registro inteiro;
  - adicionados protótipos para `chamar_proximo_atendimento()`, `listar_fila()` e `exibir_atendimento()`.
- `datahora.h`: adicionados protótipos para validação e leitura de datas/horários.
- `historico.h`: adicionados protótipos para inserir, consultar existência e liberar nós da lista encadeada.

As estruturas e enums originais de `Animal`, `Data`, `Hora`, `DataHorario` e `NoHistorico` foram preservados. As raças do enum `Raca` também foram mantidas.

## 3. Como compilar

É preciso um compilador C, como GCC. No terminal, abra esta pasta e execute:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c animal.c atendimento.c datahora.c historico.c entrada.c -o clinica
```

No **Linux/macOS**:

```bash
./clinica
```

No **Windows (MinGW/GCC)**:

```powershell
.\clinica.exe
```

No Linux/macOS também é possível usar `make` e `./clinica`.

## 4. Como funciona

1. Cadastre um animal, com ID único, nome, espécie, nascimento, sexo, cor, raça, porte e situação.
2. Agende um atendimento com ID único, ID de um animal cadastrado, CPF do veterinário, observação e data/hora.
3. O atendimento entra **no fim de uma fila circular** com situação `AGUARDANDO`.
4. A opção **Chamar e concluir próximo** retira o **primeiro atendimento** (FIFO), registra como `REALIZADO` na lista encadeada do histórico e libera sua vaga na fila.
5. O cancelamento remove o atendimento da fila e registra o evento como `CANCELADO` no histórico.
6. A consulta de histórico percorre a lista e **exibe somente os registros cujo `id_animal` corresponde ao solicitado**. O cadastro de animal não contém um campo de histórico duplicado.

### Operações CRUD

- `cadastro_animal()` e `cadastro_atendimento()`: criação.
- `busca_por_animal()` e `busca_por_atendimento()`: consulta por ID.
- `atualizacao_cadastro_animal()` e `atualizacao_cadastro_atendimento()`: atualização.
- `excluir_animal()` e `excluir_atendimento()`: exclusão.
- `cadastro_situacao_animal()` e `cadastro_situacao_atendimento()`: mudança de estado.

O cadastro e a atualização de animais **fazem perguntas no terminal**, pois os protótipos originais dessas funções não recebem todos os dados do animal como parâmetros. Já as funções da fila recebem uma estrutura `Atendimento` pronta.

### Regras desta versão

- Até 100 animais cadastrados e 100 atendimentos aguardando na fila.
- O CPF é **apenas validado quanto ao formato de 11 dígitos**, não quanto aos dígitos verificadores oficiais.
- A raça é escolhida dentro das opções compatíveis com a espécie.
- IDs de animais devem ser únicos. IDs de atendimentos não podem ser repetidos nem reutilizados após encerramento.
- A exclusão de um animal que tenha atendimentos pendentes ou registros no histórico é bloqueada para preservar a referência por ID. É possível alterar sua situação para `INATIVO`.
- Exclusão no **meio** da fila custa O(n), porque desloca os registros restantes; chamar o primeiro custa O(1).
- Os horários são registrados, mas a fila é **FIFO por ordem de cadastro**, não ordenada cronologicamente pelo horário da consulta.
- A situação `EM_TRATAMENTO` da `struct Animal` é diferente da situação `REALIZADO/CANCELADO` do atendimento.

## 5. Testes

Compile e execute os testes de estruturas:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic testes/teste_estruturas.c animal.c atendimento.c datahora.c historico.c entrada.c -o testes/teste_estruturas
./testes/teste_estruturas
```

Saída esperada: `TODOS OS TESTES PASSARAM!`

Para testar uma sequência completa de operações do menu:

```bash
./clinica < testes/roteiro_demo.txt
```

## 6. Próximas evoluções possíveis

Salvar os registros em arquivos (`.csv`/`.bin`) ou conectar ao MySQL, cadastrar tutores e veterinários em tabelas próprias, validar CPF por dígitos verificadores, gerenciar prioridade de emergência e separar agenda por data da fila de espera.
