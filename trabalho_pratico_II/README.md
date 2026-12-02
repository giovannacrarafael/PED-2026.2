# Clínica veterinária — simulação em C

## Arquivos
- `animal.h` / `animal.c`: cadastro, busca, atualização, situação e exclusão de animais em array.
- `atendimento.h`: definição do registro de atendimento.
- `fila.h` / `fila.c`: fila circular e operações sobre atendimentos pendentes.
- `historico.h` / `historico.c`: lista encadeada para armazenar registros concluídos e consultar o histórico derivado por animal.
- `data_hora.h` / `data_hora.c`: datas, horários e validações.
- `main.c`: demonstração executável.

## Compilar
```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c animal.c fila.c historico.c data_hora.c -o clinica
./clinica
```

## Observações
- Projeto demonstrativo em memória: os dados se perdem ao encerrar o programa.
- `cadastro_animal` e `atualizacao_cadastro_animal` fazem leitura pelo terminal; as demais funções recebem os dados por parâmetros.
- Não existe uma conexão real com SQL; a estrutura imita operações de cadastro e consulta.
- O histórico deve ser alimentado quando um atendimento é concluído, conforme o exemplo `main.c`.
- `chamar_proximo_atendimento` retira a entrada da fila. O chamador é responsável por salvá-la no histórico.
- As funções de manutenção da fila permitem alterar/remover qualquer item pelo ID; portanto elas vão além da semântica FIFO tradicional.
- O cadastro de animais não impede exclusão de um animal referenciado em atendimentos; essa regra de integridade pode ser adicionada depois.
