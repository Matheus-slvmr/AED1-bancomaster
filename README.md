# AED1 - Banco Master

Sistema bancario simplificado em linguagem **C** desenvolvido para a disciplina de **Algoritmos e Estruturas de Dados I (AED1)**, com todo o codigo concentrado em um unico arquivo (`main.c`), sem prototipos, seguindo o padrao de escrita dos algoritmos da disciplina.

---

## Grupo

- **Matheus Silva**
- **Matheus Marquez**
- **Paulo Cesar**
- **Felipe Fernandez**
- **Gabriel Alves**

---

## Como compilar e executar

```bash
gcc main.c -o bancomaster.exe
./bancomaster.exe
```

---

## Estruturas de dados utilizadas

| Estrutura | Tipo em `main.c` | Aplicacao no sistema |
| :--- | :--- | :--- |
| **Vetor (Lista Linear Estatica)** | `Lista_est` (`Conta item[MAX]`) | Armazena ate 100 contas ordenadas por `id`, com cadastro, busca, listagem, remocao, deposito, saque e Pix. |
| **Lista Encadeada Dinamica (com celula-cabeca)** | `Lista_enc` (`Caixa_mov`, `Ponteiro_mov`) | Registra o extrato/historico de movimentacoes de cada conta. |
| **Pilha Dinamica Encadeada (LIFO)** | `Pilha_din_enc` (`Caixa_pilha`, `Ponteiro_pilha`) | Empilha depositos, saques e Pix para desfazer a ultima operacao (Undo). |
| **Fila Dinamica Encadeada (FIFO com celula-cabeca)** | `Fila_din_enc` (`Caixa_fila`, `Ponteiro_fila`) | Gerencia a fila de boletos pendentes, com exibicao via fila auxiliar (`F1`) e pagamento em ordem de chegada. |
| **Arquivos Binarios** | `FILE *fp` (`contas.bin`) | Salva as contas ao sair pela opcao `0` (`fwrite`) e carrega automaticamente ao abrir o programa (`fread`). |

---

## Funcionalidades do Menu Principal

1. **`[1]` Contas (Cadastrar / Listar / Remover) `[Vetor]`** — Cadastra contas com ID unico, nome e saldo inicial nao negativo; lista todas as contas ordenadas por ID; remove contas existentes.
2. **`[2]` Depositar / Sacar / Pix `[Vetor]`** — Realiza depositos, saques (com validacao de saldo) e transferencias Pix entre duas contas distintas, registrando cada operacao no extrato e na pilha de desfazer.
3. **`[3]` Extrato da Conta `[Lista]`** — Exibe todas as movimentacoes registradas para o ID informado (tipo, valor e saldo apos a operacao).
4. **`[4]` Desfazer Ultima Operacao `[Pilha]`** — Estorna a ultima operacao registrada no topo da pilha (Deposito, Saque ou Pix), atualiza os saldos e registra o estorno no extrato.
5. **`[5]` Fila de Boletos `[Fila]`** — Enfileira boletos, lista a fila pendente preservando a ordem FIFO e realiza o pagamento em lote na ordem de chegada.
6. **`[0]` Sair e Salvar `[Arquivo]`** — Grava as contas em `contas.bin`, libera toda a memoria dinamica (lista, pilha e fila) e encerra o sistema.

---

## Resumo das funcoes em `main.c`

- **Auxiliares:** `Limpar_buffer`, `Remover_quebra_linha`
- **TAD Vetor (`Lista_est`):** `Criar_Lista_Vazia`, `Verifica_Lista_Vazia`, `Verifica_Lista_Cheia`, `Buscar_Conta`, `Inserir_Conta`, `Remover_Conta`, `Exibir_Contas`
- **TAD Lista Encadeada (`Lista_enc`):** `Criar_Lista_Enc_Vazia`, `Inserir_Movimentacao`, `Exibir_Extrato`, `Liberar_Lista_Enc`
- **TAD Pilha (`Pilha_din_enc`):** `Criar_Pilha_Vazia`, `Verifica_Pilha_Vazia`, `Empilhar`, `Desempilhar`, `Liberar_Pilha`
- **TAD Fila (`Fila_din_enc`):** `Criar_Fila_Vazia`, `Verifica_Fila_Vazia`, `Enfileirar`, `Desenfileirar`, `Exibir_Fila`, `Liberar_Fila`
- **Arquivos Binarios:** `Gravar_Contas`, `Carregar_Contas`
- **Menus e Controle:** `Menu_Contas`, `Menu_Operacoes`, `Desfazer_Operacao`, `Menu_Boletos`, `Menu_Principal`, `main`

---

## Arquivos do projeto

- `main.c` — Codigo-fonte completo em C (usa apenas `stdio.h`, `stdlib.h` e `string.h`).
- `bancomaster.exe` — Executavel compilado.
- `contas.bin` — Arquivo binario gerado pelo sistema com as contas salvas.
- `Documentacao_BancoMaster_AED1.pdf` — Documentacao completa do projeto em PDF.
- `BancoMaster_AED1_Grupo.zip` — Pacote zipado pronto para entrega.
