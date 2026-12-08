#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100
#define OP_DEPOSITO 1
#define OP_SAQUE 2
#define OP_PIX 3
#define ARQ_CONTAS "contas.bin"

typedef struct {
    int id;
    char nome[40];
    float saldo;
} Conta;

typedef struct {
    Conta item[MAX];
    int prim, ult, tam;
} Lista_est;

typedef struct {
    int id_conta;
    char tipo[20];
    float valor;
    float saldo_apos;
} Movimentacao;

typedef struct Cx_mov {
    Movimentacao elem;
    struct Cx_mov *prox;
} Caixa_mov;

typedef Caixa_mov *Ponteiro_mov;

typedef struct {
    Ponteiro_mov prim, ult;
    int tam;
} Lista_enc;

typedef struct {
    int tipo;
    int id_origem;
    int id_destino;
    float valor;
} Operacao;

typedef struct Cx_pilha {
    Operacao item;
    struct Cx_pilha *prox;
} Caixa_pilha;

typedef Caixa_pilha *Ponteiro_pilha;

typedef struct {
    Ponteiro_pilha topo;
    int tam;
} Pilha_din_enc;

typedef struct {
    int codigo;
    int id_conta;
    float valor;
} Boleto;

typedef struct Cx_fila {
    Boleto item;
    struct Cx_fila *prox;
} Caixa_fila;

typedef Caixa_fila *Ponteiro_fila;

typedef struct {
    Ponteiro_fila inicio, fim;
    int tam;
} Fila_din_enc;

void Limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void Remover_quebra_linha(char s[]) {
    int i;
    for (i = 0; s[i] != '\0'; i++) {
        if (s[i] == '\n') {
            s[i] = '\0';
            break;
        }
    }
}

// TAD VETOR (LISTA LINEAR ESTATICA) - Contas Bancarias
void Criar_Lista_Vazia(Lista_est *L) {
    L->prim = 0;
    L->ult = 0;
    L->tam = 0;
}

int Verifica_Lista_Vazia(Lista_est L) {
    return (L.prim == L.ult);
}

int Verifica_Lista_Cheia(Lista_est L) {
    return (L.ult == MAX);
}

int Buscar_Conta(Lista_est L, int id) {
    int i;
    i = L.prim;
    while ((i < L.ult) && (id > L.item[i].id)) {
        i++;
    }
    if ((i == L.ult) || (id != L.item[i].id)) {
        return -1;
    }
    return i;
}

void Inserir_Conta(Lista_est *L, Conta X) {
    int i, j;
    if (Verifica_Lista_Cheia(*L)) {
        printf("\nA LISTA ESTA CHEIA - INSERE\n");
        return;
    }
    i = L->prim;
    while ((i < L->ult) && (X.id > L->item[i].id)) {
        i++;
    }
    if ((i < L->ult) && (X.id == L->item[i].id)) {
        printf("\nJA EXISTE CONTA COM O ID %d\n", X.id);
        return;
    }
    for (j = L->ult; j > i; j--) {
        L->item[j] = L->item[j - 1];
    }
    L->item[i] = X;
    L->ult++;
    L->tam++;
    printf("\nCONTA CADASTRADA COM SUCESSO\n");
}

void Remover_Conta(Lista_est *L, Conta *X) {
    int i, j;
    if (Verifica_Lista_Vazia(*L)) {
        printf("\nA LISTA ESTA VAZIA - REMOVE\n");
        return;
    }
    i = L->prim;
    while ((i < L->ult) && (X->id > L->item[i].id)) {
        i++;
    }
    if ((i == L->ult) || (X->id != L->item[i].id)) {
        printf("\nCONTA %d NAO ENCONTRADA - REMOVE\n", X->id);
        return;
    }
    *X = L->item[i];
    for (j = i; j < L->ult - 1; j++) {
        L->item[j] = L->item[j + 1];
    }
    L->ult--;
    L->tam--;
    printf("\nCONTA %d (%s) REMOVIDA\n", X->id, X->nome);
}

void Exibir_Contas(Lista_est L) {
    int i;
    if (Verifica_Lista_Vazia(L)) {
        printf("\nA LISTA ESTA VAZIA - EXIBIR\n");
        return;
    }
    printf("\n=== CONTAS (%d) ===\n", L.tam);
    for (i = L.prim; i < L.ult; i++) {
        printf("ID: %d | Titular: %-20s | Saldo: R$ %.2f\n",
               L.item[i].id, L.item[i].nome, L.item[i].saldo);
    }
}

// TAD LISTA ENCADEADA DINAMICA - Extrato da Conta
void Criar_Lista_Enc_Vazia(Lista_enc *H) {
    H->prim = (Ponteiro_mov) malloc(sizeof(Caixa_mov));
    H->ult = H->prim;
    H->ult->prox = NULL;
    H->tam = 0;
}

void Inserir_Movimentacao(Lista_enc *H, int id, const char *tipo, float valor, float saldo) {
    Ponteiro_mov p;
    p = (Ponteiro_mov) malloc(sizeof(Caixa_mov));
    if (p == NULL) {
        return;
    }
    p->elem.id_conta = id;
    snprintf(p->elem.tipo, sizeof(p->elem.tipo), "%s", tipo);
    p->elem.valor = valor;
    p->elem.saldo_apos = saldo;
    p->prox = H->ult->prox;
    H->ult->prox = p;
    H->ult = p;
    H->tam++;
}

void Exibir_Extrato(Lista_enc H, int id) {
    Ponteiro_mov p;
    int achou;
    achou = 0;
    p = H.prim;
    printf("\n=== EXTRATO CONTA %d ===\n", id);
    while (p != H.ult) {
        if (p->prox->elem.id_conta == id) {
            printf("%-16s | R$ %8.2f | Saldo: R$ %8.2f\n",
                   p->prox->elem.tipo, p->prox->elem.valor, p->prox->elem.saldo_apos);
            achou = 1;
        }
        p = p->prox;
    }
    if (!achou) {
        printf("Nenhuma movimentacao.\n");
    }
}

void Liberar_Lista_Enc(Lista_enc *H) {
    Ponteiro_mov p, aux;
    p = H->prim;
    while (p != NULL) {
        aux = p;
        p = p->prox;
        free(aux);
    }
}

// TAD PILHA DINAMICA ENCADEADA - Desfazer Ultima Operacao (Undo)
void Criar_Pilha_Vazia(Pilha_din_enc *P) {
    P->topo = NULL;
    P->tam = 0;
}

int Verifica_Pilha_Vazia(Pilha_din_enc P) {
    return (P.topo == NULL);
}

void Empilhar(Pilha_din_enc *P, int tipo, int orig, int dest, float valor) {
    Ponteiro_pilha A;
    A = (Ponteiro_pilha) malloc(sizeof(Caixa_pilha));
    if (A == NULL) {
        return;
    }
    A->item.tipo = tipo;
    A->item.id_origem = orig;
    A->item.id_destino = dest;
    A->item.valor = valor;
    A->prox = P->topo;
    P->topo = A;
    P->tam++;
}

int Desempilhar(Pilha_din_enc *P, Operacao *X) {
    Ponteiro_pilha A;
    if (Verifica_Pilha_Vazia(*P)) {
        return 0;
    }
    A = P->topo;
    *X = A->item;
    P->topo = A->prox;
    P->tam--;
    free(A);
    return 1;
}

void Liberar_Pilha(Pilha_din_enc *P) {
    Operacao X;
    while (Desempilhar(P, &X)) {
    }
}

// TAD FILA DINAMICA ENCADEADA - Boletos (FIFO)
void Criar_Fila_Vazia(Fila_din_enc *F) {
    Ponteiro_fila A;
    A = (Ponteiro_fila) malloc(sizeof(Caixa_fila));
    A->prox = NULL;
    F->inicio = A;
    F->fim = A;
    F->tam = 0;
}

int Verifica_Fila_Vazia(Fila_din_enc F) {
    return (F.inicio == F.fim);
}

void Enfileirar(Fila_din_enc *F, Boleto X) {
    Ponteiro_fila A;
    A = (Ponteiro_fila) malloc(sizeof(Caixa_fila));
    if (A == NULL) {
        return;
    }
    A->item = X;
    A->prox = F->fim->prox;
    F->fim->prox = A;
    F->fim = A;
    F->tam++;
}

int Desenfileirar(Fila_din_enc *F, Boleto *X) {
    Ponteiro_fila A;
    if (Verifica_Fila_Vazia(*F)) {
        return 0;
    }
    A = F->inicio;
    F->inicio = A->prox;
    if (X != NULL) {
        *X = F->inicio->item;
    }
    F->tam--;
    free(A);
    return 1;
}

void Liberar_Fila(Fila_din_enc *F) {
    while (!Verifica_Fila_Vazia(*F)) {
        Desenfileirar(F, NULL);
    }
    free(F->inicio);
}

void Exibir_Fila(Fila_din_enc *F) {
    Fila_din_enc F1;
    Boleto X;
    int i;
    if (Verifica_Fila_Vazia(*F)) {
        printf("\nA FILA ESTA VAZIA - EXIBIR\n");
        return;
    }
    Criar_Fila_Vazia(&F1);
    i = 1;
    printf("\n=== FILA DE BOLETOS (%d) ===\n", F->tam);
    while (!Verifica_Fila_Vazia(*F)) {
        Desenfileirar(F, &X);
        printf("[%d] Boleto #%d | Conta: %d | R$ %.2f\n", i, X.codigo, X.id_conta, X.valor);
        Enfileirar(&F1, X);
        i++;
    }
    while (!Verifica_Fila_Vazia(F1)) {
        Desenfileirar(&F1, &X);
        Enfileirar(F, X);
    }
    Liberar_Fila(&F1);
}

// TAD ARQUIVOS BINARIOS - Salvar e Carregar Contas (contas.bin)
void Gravar_Contas(Lista_est L) {
    FILE *fp;
    fp = fopen(ARQ_CONTAS, "wb");
    if (fp != NULL) {
        fwrite(&L, sizeof(Lista_est), 1, fp);
        fclose(fp);
    }
}

void Carregar_Contas(Lista_est *L) {
    FILE *fp;
    fp = fopen(ARQ_CONTAS, "rb");
    if (fp != NULL) {
        fread(L, sizeof(Lista_est), 1, fp);
        fclose(fp);
    }
}

// Funcionalidade 1: Contas [VETOR]
void Menu_Contas(Lista_est *L) {
    int op;
    Conta X;
    printf("\n[1] Cadastrar  [2] Listar  [3] Remover: ");
    if (scanf("%d", &op) != 1) {
        op = -1;
    }
    Limpar_buffer();

    if (op == 1) {
        printf("ID: ");
        if (scanf("%d", &X.id) != 1 || X.id <= 0) {
            Limpar_buffer();
            printf("ID invalido.\n");
            return;
        }
        Limpar_buffer();
        printf("Nome: ");
        fgets(X.nome, sizeof(X.nome), stdin);
        Remover_quebra_linha(X.nome);
        printf("Saldo inicial: ");
        if (scanf("%f", &X.saldo) != 1 || X.saldo < 0.0f) {
            Limpar_buffer();
            printf("Saldo invalido.\n");
            return;
        }
        Limpar_buffer();
        Inserir_Conta(L, X);
    } else if (op == 2) {
        Exibir_Contas(*L);
    } else if (op == 3) {
        printf("ID para remover: ");
        if (scanf("%d", &X.id) == 1) {
            Limpar_buffer();
            Remover_Conta(L, &X);
        } else {
            Limpar_buffer();
        }
    }
}

// Funcionalidade 2: Deposito, Saque e Pix [VETOR + LISTA + PILHA]
void Menu_Operacoes(Lista_est *L, Lista_enc *H, Pilha_din_enc *P) {
    int op, id1, id2, p1, p2;
    float valor;
    printf("\n[1] Depositar  [2] Sacar  [3] Pix: ");
    if (scanf("%d", &op) != 1 || op < 1 || op > 3) {
        Limpar_buffer();
        printf("Opcao invalida.\n");
        return;
    }
    Limpar_buffer();

    printf("ID da conta: ");
    if (scanf("%d", &id1) != 1) {
        Limpar_buffer();
        return;
    }
    Limpar_buffer();
    p1 = Buscar_Conta(*L, id1);
    if (p1 == -1) {
        printf("Conta %d nao encontrada.\n", id1);
        return;
    }

    if (op == 3) {
        printf("ID da conta destino: ");
        if (scanf("%d", &id2) != 1) {
            Limpar_buffer();
            return;
        }
        Limpar_buffer();
        p2 = Buscar_Conta(*L, id2);
        if (p2 == -1 || id1 == id2) {
            printf("Conta destino invalida.\n");
            return;
        }
    }

    printf("Valor (R$): ");
    if (scanf("%f", &valor) != 1 || valor <= 0.0f) {
        Limpar_buffer();
        printf("Valor invalido.\n");
        return;
    }
    Limpar_buffer();

    if (op == 1) {
        L->item[p1].saldo = L->item[p1].saldo + valor;
        Inserir_Movimentacao(H, id1, "Deposito", valor, L->item[p1].saldo);
        Empilhar(P, OP_DEPOSITO, id1, -1, valor);
        printf("DEPOSITO OK | Saldo: R$ %.2f\n", L->item[p1].saldo);
    } else if (op == 2) {
        if (valor > L->item[p1].saldo) {
            printf("Saldo insuficiente.\n");
            return;
        }
        L->item[p1].saldo = L->item[p1].saldo - valor;
        Inserir_Movimentacao(H, id1, "Saque", valor, L->item[p1].saldo);
        Empilhar(P, OP_SAQUE, id1, -1, valor);
        printf("SAQUE OK | Saldo: R$ %.2f\n", L->item[p1].saldo);
    } else {
        if (valor > L->item[p1].saldo) {
            printf("Saldo insuficiente.\n");
            return;
        }
        L->item[p1].saldo = L->item[p1].saldo - valor;
        L->item[p2].saldo = L->item[p2].saldo + valor;
        Inserir_Movimentacao(H, id1, "Pix Enviado", valor, L->item[p1].saldo);
        Inserir_Movimentacao(H, id2, "Pix Recebido", valor, L->item[p2].saldo);
        Empilhar(P, OP_PIX, id1, id2, valor);
        printf("PIX OK | Origem: R$ %.2f | Destino: R$ %.2f\n",
               L->item[p1].saldo, L->item[p2].saldo);
    }
}

// Funcionalidade 4: Desfazer Ultima Operacao [PILHA + VETOR + LISTA]
void Desfazer_Operacao(Pilha_din_enc *P, Lista_est *L, Lista_enc *H) {
    Operacao X;
    int p1, p2;
    if (Verifica_Pilha_Vazia(*P)) {
        printf("\nA PILHA ESTA VAZIA - DESEMPILHAR\n");
        return;
    }
    X = P->topo->item;
    p1 = Buscar_Conta(*L, X.id_origem);
    if (p1 == -1) {
        printf("Conta nao encontrada.\n");
        return;
    }

    if (X.tipo == OP_DEPOSITO) {
        if (L->item[p1].saldo < X.valor) {
            printf("Saldo insuficiente para estornar.\n");
            return;
        }
        Desempilhar(P, &X);
        L->item[p1].saldo = L->item[p1].saldo - X.valor;
        Inserir_Movimentacao(H, X.id_origem, "Estorno Dep.", X.valor, L->item[p1].saldo);
        printf("DEPOSITO DESFEITO | Saldo: R$ %.2f\n", L->item[p1].saldo);
    } else if (X.tipo == OP_SAQUE) {
        Desempilhar(P, &X);
        L->item[p1].saldo = L->item[p1].saldo + X.valor;
        Inserir_Movimentacao(H, X.id_origem, "Estorno Saque", X.valor, L->item[p1].saldo);
        printf("SAQUE DESFEITO | Saldo: R$ %.2f\n", L->item[p1].saldo);
    } else if (X.tipo == OP_PIX) {
        p2 = Buscar_Conta(*L, X.id_destino);
        if (p2 == -1 || L->item[p2].saldo < X.valor) {
            printf("Nao foi possivel estornar o Pix.\n");
            return;
        }
        Desempilhar(P, &X);
        L->item[p2].saldo = L->item[p2].saldo - X.valor;
        L->item[p1].saldo = L->item[p1].saldo + X.valor;
        Inserir_Movimentacao(H, X.id_origem, "Estorno Pix", X.valor, L->item[p1].saldo);
        Inserir_Movimentacao(H, X.id_destino, "Estorno Pix", X.valor, L->item[p2].saldo);
        printf("PIX DESFEITO | Origem: R$ %.2f | Destino: R$ %.2f\n",
               L->item[p1].saldo, L->item[p2].saldo);
    }
}

// Funcionalidade 5: Fila de Boletos [FILA + VETOR + LISTA]
void Menu_Boletos(Fila_din_enc *F, Lista_est *L, Lista_enc *H) {
    int op, pos;
    Boleto B;
    printf("\n[1] Enfileirar  [2] Listar  [3] Pagar fila: ");
    if (scanf("%d", &op) != 1) {
        op = -1;
    }
    Limpar_buffer();

    if (op == 1) {
        printf("Codigo do boleto: ");
        if (scanf("%d", &B.codigo) != 1) {
            Limpar_buffer();
            return;
        }
        Limpar_buffer();
        printf("ID da conta: ");
        if (scanf("%d", &B.id_conta) != 1) {
            Limpar_buffer();
            return;
        }
        Limpar_buffer();
        printf("Valor (R$): ");
        if (scanf("%f", &B.valor) != 1 || B.valor <= 0.0f) {
            Limpar_buffer();
            return;
        }
        Limpar_buffer();
        Enfileirar(F, B);
        printf("BOLETO #%d ENFILEIRADO\n", B.codigo);
    } else if (op == 2) {
        Exibir_Fila(F);
    } else if (op == 3) {
        if (Verifica_Fila_Vazia(*F)) {
            printf("\nA FILA ESTA VAZIA - DESENFILEIRAR\n");
            return;
        }
        while (Desenfileirar(F, &B)) {
            pos = Buscar_Conta(*L, B.id_conta);
            if (pos == -1 || B.valor > L->item[pos].saldo) {
                printf("Boleto #%d -> REJEITADO\n", B.codigo);
            } else {
                L->item[pos].saldo = L->item[pos].saldo - B.valor;
                Inserir_Movimentacao(H, B.id_conta, "Boleto Pago", B.valor, L->item[pos].saldo);
                printf("Boleto #%d -> PAGO | Saldo conta %d: R$ %.2f\n",
                       B.codigo, B.id_conta, L->item[pos].saldo);
            }
        }
    }
}

// Menu principal
void Menu_Principal() {
    printf("\n+=================================================+\n");
    printf("|            BANCO MASTER - AED1                  |\n");
    printf("+=================================================+\n");
    printf("| [1] Contas (Cadastrar/Listar/Remover)  [Vetor]  |\n");
    printf("| [2] Depositar / Sacar / Pix            [Vetor]  |\n");
    printf("| [3] Extrato da Conta                   [Lista]  |\n");
    printf("| [4] Desfazer Ultima Operacao           [Pilha]  |\n");
    printf("| [5] Fila de Boletos                    [Fila]   |\n");
    printf("| [0] Sair e Salvar                      [Arquivo]|\n");
    printf("+=================================================+\n");
    printf("Opcao: ");
}

// Funcao principal
int main() {
    Lista_est L;
    Lista_enc H;
    Pilha_din_enc P;
    Fila_din_enc F;
    int op, id;

    Criar_Lista_Vazia(&L);
    Criar_Lista_Enc_Vazia(&H);
    Criar_Pilha_Vazia(&P);
    Criar_Fila_Vazia(&F);
    Carregar_Contas(&L);

    do {
        Menu_Principal();
        if (scanf("%d", &op) != 1) {
            op = -1;
        }
        Limpar_buffer();

        switch (op) {
            case 1:
                Menu_Contas(&L);
                break;
            case 2:
                Menu_Operacoes(&L, &H, &P);
                break;
            case 3:
                printf("ID da conta: ");
                if (scanf("%d", &id) == 1) {
                    Limpar_buffer();
                    Exibir_Extrato(H, id);
                } else {
                    Limpar_buffer();
                }
                break;
            case 4:
                Desfazer_Operacao(&P, &L, &H);
                break;
            case 5:
                Menu_Boletos(&F, &L, &H);
                break;
            case 0:
                Gravar_Contas(L);
                printf("\nDADOS SALVOS EM %s! ATE LOGO.\n", ARQ_CONTAS);
                break;
            default:
                printf("\nOPCAO INVALIDA\n");
                break;
        }
    } while (op != 0);

    Liberar_Lista_Enc(&H);
    Liberar_Pilha(&P);
    Liberar_Fila(&F);
    return 0;
}
