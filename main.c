#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX 100
#define MESES 12
#define MAX_OPERACOES 10
#define CODIGO_OP_SAQUE 1
#define ARQUIVO_HISTORICO "historico.data"
#define VERSAO_HISTORICO -2
#define OP_DEPOSITO 1
#define OP_SAQUE 2
#define OP_TRANSFERENCIA 3

typedef struct {
    int id;
    char nome[40];
    char cpf[15];
    float saldo;
} Conta;

typedef struct {
    Conta item[MAX];
    int prim, ult, tam;
} Lista_est;

typedef struct {
    int idConta;
    char tipo[30];
    float valor;
    float saldoApos;
} Movimentacao_antiga;

typedef struct {
    int idConta;
    char tipo[30];
    float valor;
    float saldoApos;
    int mes;
    int ano;
} Movimentacao;

typedef struct No_mov {
    Movimentacao item;
    struct No_mov *prox;
} No_mov;

typedef struct {
    No_mov *prim;
    No_mov *ult;
    int tam;
} Lista_enc;

typedef struct {
    int codigo;
    char descricao[40];
    float tarifa;
    int ativo;
} Operacao_tarifa;

typedef struct {
    Operacao_tarifa itens[MAX_OPERACOES];
    int total;
} Tabela_tarifas;

typedef struct {
    int codigo_boleto;
    int id_conta;
    char cedente[40];
    float valor;
} Boleto;

typedef struct No_boleto {
    Boleto dado;
    struct No_boleto *prox;
} No_boleto;

typedef struct {
    No_boleto *inicio;
    No_boleto *fim;
    int tam;
} Fila_boletos;

typedef struct {
    char mensagem[120];
} Notificacao;

typedef struct No_notificacao {
    Notificacao dado;
    struct No_notificacao *ant;
    struct No_notificacao *prox;
} No_notificacao;

typedef struct {
    No_notificacao *inicio;
    No_notificacao *fim;
    int tam;
} Deque_notificacoes;

typedef struct {
    int tipo;
    int id_origem;
    int id_destino;
    float valor;
} Operacao;

typedef struct No_pilha {
    Operacao item;
    struct No_pilha *prox;
} No_pilha;

typedef struct {
    int tamanho;
    No_pilha *topo;
} Pilha;

void Limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void Espacar_tela() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("\n");
    }
}

void Pausar_tela() {
    printf("\nPressione ENTER para continuar...");
    Limpar_buffer();
    Espacar_tela();
}

void Remover_quebra_linha(char texto[]) {
    int i;
    for (i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == '\n') {
            texto[i] = '\0';
            break;
        }
    }
}

void Criar_deque_vazia(Deque_notificacoes *D) {
    D->inicio = NULL;
    D->fim = NULL;
    D->tam = 0;
}

int Verifica_deque_vazia(Deque_notificacoes D) {
    return (D.inicio == NULL);
}

int Inserir_inicio_deque(Deque_notificacoes *D, Notificacao N) {
    No_notificacao *novo = (No_notificacao *)malloc(sizeof(No_notificacao));
    if (novo == NULL) {
        return 0;
    }
    novo->dado = N;
    novo->ant = NULL;
    novo->prox = D->inicio;
    if (D->inicio == NULL) {
        D->fim = novo;
    } else {
        D->inicio->ant = novo;
    }
    D->inicio = novo;
    D->tam++;
    return 1;
}

int Inserir_fim_deque(Deque_notificacoes *D, Notificacao N) {
    No_notificacao *novo = (No_notificacao *)malloc(sizeof(No_notificacao));
    if (novo == NULL) {
        return 0;
    }
    novo->dado = N;
    novo->ant = D->fim;
    novo->prox = NULL;
    if (D->fim == NULL) {
        D->inicio = novo;
    } else {
        D->fim->prox = novo;
    }
    D->fim = novo;
    D->tam++;
    return 1;
}

int Remover_inicio_deque(Deque_notificacoes *D, Notificacao *N) {
    No_notificacao *removido;
    if (Verifica_deque_vazia(*D)) {
        return 0;
    }
    removido = D->inicio;
    if (N != NULL) {
        *N = removido->dado;
    }
    D->inicio = removido->prox;
    if (D->inicio == NULL) {
        D->fim = NULL;
    } else {
        D->inicio->ant = NULL;
    }
    free(removido);
    D->tam--;
    return 1;
}

int Remover_fim_deque(Deque_notificacoes *D, Notificacao *N) {
    No_notificacao *removido;
    if (Verifica_deque_vazia(*D)) {
        return 0;
    }
    removido = D->fim;
    if (N != NULL) {
        *N = removido->dado;
    }
    D->fim = removido->ant;
    if (D->fim == NULL) {
        D->inicio = NULL;
    } else {
        D->fim->prox = NULL;
    }
    free(removido);
    D->tam--;
    return 1;
}

void Registrar_notificacao(Deque_notificacoes *D, const char *mensagem) {
    Notificacao N;
    snprintf(N.mensagem, sizeof(N.mensagem), "%s", mensagem);
    if (!Inserir_inicio_deque(D, N)) {
        printf("\nAVISO: NAO FOI POSSIVEL ARMAZENAR A NOTIFICACAO\n");
    }
}

void Limpar_deque_notificacoes(Deque_notificacoes *D) {
    while (!Verifica_deque_vazia(*D)) {
        Remover_fim_deque(D, NULL);
    }
}

void Liberar_deque_notificacoes(Deque_notificacoes *D) {
    Limpar_deque_notificacoes(D);
}

void Criar_pilha_vazia(Pilha *P) {
    P->topo = NULL;
    P->tamanho = 0;
}

int Verifica_pilha_vazia(Pilha P) {
    return (P.topo == NULL);
}

void Empilhar_operacao(Pilha *P, Operacao X) {
    No_pilha *novo;
    novo = (No_pilha *) malloc(sizeof(No_pilha));
    if (novo == NULL) {
        printf("\nERRO: NAO FOI POSSIVEL ALOCAR A OPERACAO NA PILHA\n");
    } else {
        novo->item = X;
        novo->prox = P->topo;
        P->topo = novo;
        P->tamanho++;
    }
}

void Registrar_pilha_operacao(Pilha *P, int tipo, int id_origem, int id_destino, float valor) {
    Operacao X;
    X.tipo = tipo;
    X.id_origem = id_origem;
    X.id_destino = id_destino;
    X.valor = valor;
    Empilhar_operacao(P, X);
}

int Desempilhar_operacao(Pilha *P, Operacao *X) {
    No_pilha *aux;
    if (Verifica_pilha_vazia(*P)) {
        return 0;
    }
    aux = P->topo;
    *X = aux->item;
    P->topo = aux->prox;
    free(aux);
    P->tamanho--;
    return 1;
}

void Liberar_pilha(Pilha *P) {
    Operacao lixo;
    while (Desempilhar_operacao(P, &lixo)) {
    }
}
void Criar_Lista_vazia(Lista_est *L) {
    L->prim = 0;
    L->ult = 0;
    L->tam = 0;
}

int Verifica_lista_vazia(Lista_est L) {
    return (L.prim == L.ult);
}

int Verifica_lista_cheia(Lista_est L) {
    return (L.ult == MAX);
}

void Ler_conta(Conta *X) {
    printf("\nCADASTRO DE CONTA\n");
    printf("Entre com o ID da conta: ");
    scanf("%d", &X->id);
    Limpar_buffer();

    printf("Entre com o Nome do titular: ");
    fgets(X->nome, 40, stdin);
    Remover_quebra_linha(X->nome);

    printf("Entre com o CPF: ");
    fgets(X->cpf, 15, stdin);
    Remover_quebra_linha(X->cpf);

    printf("Entre com o Saldo inicial: ");
    scanf("%f", &X->saldo);
    Limpar_buffer();
}

void Exibir_conta(Conta X) {
    printf("**********************************************************\n");
    printf("ID da conta : %d\n", X.id);
    printf("Titular     : %s\n", X.nome);
    printf("CPF         : %s\n", X.cpf);
    printf("Saldo       : R$ %.2f\n", X.saldo);
    printf("**********************************************************\n");
}

int Insere_elemento_lista(Lista_est *L, Conta X) {
    int i, j;
    if (Verifica_lista_cheia(*L)) {
        printf("\nA LISTA DE CONTAS ESTA CHEIA - INSERE\n");
        return 0;
    } else {
        i = L->prim;
        while ((i < L->ult) && (X.id > L->item[i].id)) {
            i++;
        }
        if ((i < L->ult) && (X.id == L->item[i].id)) {
            printf("\nJA EXISTE UMA CONTA COM O ID %d\n", X.id);
            return 0;
        } else {
            if (i == L->ult) {
                L->item[i] = X;
            } else {
                for (j = L->ult; j > i; j--) {
                    L->item[j] = L->item[j - 1];
                }
                L->item[i] = X;
            }
            L->ult++;
            L->tam++;
            printf("\nINSERCAO REALIZADA COM SUCESSO\n");
            return 1;
        }
    }
}

int Remove_elemento_lista(Lista_est *L, Conta *X) {
    int i, j;
    if (Verifica_lista_vazia(*L)) {
        printf("\nA LISTA DE CONTAS ESTA VAZIA - REMOVE\n");
        return 0;
    } else {
        i = L->prim;
        while ((i < L->ult) && (X->id > L->item[i].id)) {
            i++;
        }
        if ((i == L->ult) || (X->id != L->item[i].id)) {
            printf("\nA CONTA COM ID %d NAO ESTA NA LISTA - REMOVE\n", X->id);
            return 0;
        } else {
            *X = L->item[i];
            for (j = i; j < L->ult - 1; j++) {
                L->item[j] = L->item[j + 1];
            }
            L->ult--;
            L->tam--;
            printf("\nCONTA REMOVIDA COM SUCESSO\n");
            Exibir_conta(*X);
            return 1;
        }
    }
}

void Consultar_conta_lista(Lista_est L, int id) {
    int i;
    if (Verifica_lista_vazia(L)) {
        printf("\nA LISTA DE CONTAS ESTA VAZIA - CONSULTA\n");
    } else {
        i = L.prim;
        while ((i < L.ult) && (id > L.item[i].id)) {
            i++;
        }
        if ((i == L.ult) || (id != L.item[i].id)) {
            printf("\nCONTA NAO ENCONTRADA - CONSULTA\n");
        } else {
            Exibir_conta(L.item[i]);
        }
    }
}

void Exibir_lista_estatica(Lista_est L) {
    int i;
    if (Verifica_lista_vazia(L)) {
        printf("\nA LISTA DE CONTAS ESTA VAZIA - EXIBIR LISTA\n");
    } else {
        printf("\n======= RELATORIO DE CONTAS CADASTRADAS (%d) =======\n", L.tam);
        for (i = L.prim; i < L.ult; i++) {
            Exibir_conta(L.item[i]);
        }
        printf("=================== FIM DA LISTA ===================\n");
    }
}

void Menu_cadastro_contas(Lista_est *L, Deque_notificacoes *D) {
    int op, id;
    Conta X;
    char mensagem[120];

    do {
        printf("+==========================================================+\n");
        printf("|             1. CADASTRO DE CONTAS [VETOR]                |\n");
        printf("+==========================================================+\n");
        printf("|  [1] Cadastrar nova conta                                |\n");
        printf("|  [2] Remover conta por ID                                |\n");
        printf("|  [3] Consultar conta por ID                              |\n");
        printf("|  [4] Listar todas as contas                              |\n");
        printf("+----------------------------------------------------------+\n");
        printf("|  [0] Voltar ao menu principal                            |\n");
        printf("+==========================================================+\n");
        printf("Opcao: ");
        if (scanf("%d", &op) != 1) {
            op = -1;
        }
        Limpar_buffer();

        switch (op) {
            case 1:
                Ler_conta(&X);
                if (Insere_elemento_lista(L, X)) {
                    snprintf(mensagem, sizeof(mensagem), "Conta %d cadastrada.", X.id);
                    Registrar_notificacao(D, mensagem);
                }
                Pausar_tela();
                break;
            case 2:
                printf("\nEntre com o ID da conta para remover: ");
                scanf("%d", &id);
                Limpar_buffer();
                X.id = id;
                if (Remove_elemento_lista(L, &X)) {
                    snprintf(mensagem, sizeof(mensagem), "Conta %d removida.", X.id);
                    Registrar_notificacao(D, mensagem);
                }
                Pausar_tela();
                break;
            case 3:
                printf("\nEntre com o ID da conta para consultar: ");
                scanf("%d", &id);
                Limpar_buffer();
                Consultar_conta_lista(*L, id);
                Pausar_tela();
                break;
            case 4:
                Exibir_lista_estatica(*L);
                Pausar_tela();
                break;
            case 0:
                Espacar_tela();
                break;
            default:
                printf("\nENTRE COM A OPCAO CORRETA\n");
                Pausar_tela();
                break;
        }
    } while (op != 0);
}

int Buscar_posicao_conta(Lista_est L, int id) {
    int i;
    if (Verifica_lista_vazia(L)) {
        return -1;
    }
    i = L.prim;
    while ((i < L.ult) && (id > L.item[i].id)) {
        i++;
    }
    if ((i == L.ult) || (id != L.item[i].id)) {
        return -1;
    }
    return i;
}

void Criar_lista_enc_vazia(Lista_enc *H) {
    H->prim = NULL;
    H->ult = NULL;
    H->tam = 0;
}

int Verifica_lista_enc_vazia(Lista_enc H) {
    return (H.prim == NULL);
}

void Insere_movimentacao(Lista_enc *H, Movimentacao X) {
    No_mov *novo;

    novo = (No_mov *) malloc(sizeof(No_mov));
    if (novo == NULL) {
        printf("\nERRO: NAO FOI POSSIVEL ALOCAR A MOVIMENTACAO\n");
    } else {
        novo->item = X;
        novo->prox = NULL;

        if (Verifica_lista_enc_vazia(*H)) {
            H->prim = novo;
        } else {
            H->ult->prox = novo;
        }
        H->ult = novo;
        H->tam++;
    }
}

void Registrar_movimentacao(Lista_enc *H, int idConta, const char *tipo, float valor, float saldoApos) {
    Movimentacao X;
    time_t agora;
    struct tm *data;

    if (H == NULL) {
        return;
    }
    X.idConta = idConta;
    snprintf(X.tipo, sizeof(X.tipo), "%s", tipo);
    X.valor = valor;
    X.saldoApos = saldoApos;
    agora = time(NULL);
    data = localtime(&agora);
    X.mes = data != NULL ? data->tm_mon + 1 : 0;
    X.ano = data != NULL ? data->tm_year + 1900 : 0;
    Insere_movimentacao(H, X);
}

void Exibir_movimentacao(Movimentacao X) {
    printf("----------------------------------------------\n");
    if (X.mes >= 1 && X.mes <= MESES && X.ano > 0) {
        printf("Mes/Ano             : %02d/%d\n", X.mes, X.ano);
    } else {
        printf("Mes/Ano             : Nao informado (historico antigo)\n");
    }
    printf("Tipo                : %s\n", X.tipo);
    printf("Valor               : R$ %.2f\n", X.valor);
    printf("Saldo apos operacao : R$ %.2f\n", X.saldoApos);
}

void Exibir_extrato(Lista_enc H, int idConta) {
    No_mov *p;
    int encontrou;

    encontrou = 0;
    p = H.prim;
    printf("\n================ EXTRATO DA CONTA %d ================\n", idConta);

    while (p != NULL) {
        if (p->item.idConta == idConta) {
            Exibir_movimentacao(p->item);
            encontrou = 1;
        }
        p = p->prox;
    }

    if (!encontrou) {
        printf("NENHUMA MOVIMENTACAO ENCONTRADA\n");
    }
    printf("=====================================================\n");
}

void Salvar_historico(Lista_enc H) {
    FILE *arq;
    No_mov *p;
    int versao = VERSAO_HISTORICO;

    arq = fopen(ARQUIVO_HISTORICO, "wb");
    if (arq == NULL) {
        printf("\nERRO AO SALVAR O HISTORICO\n");
    } else {
        fwrite(&versao, sizeof(int), 1, arq);
        fwrite(&H.tam, sizeof(int), 1, arq);
        p = H.prim;
        while (p != NULL) {
            fwrite(&p->item, sizeof(Movimentacao), 1, arq);
            p = p->prox;
        }
        fclose(arq);
    }
}

void Carregar_historico(Lista_enc *H) {
    FILE *arq;
    Movimentacao X;
    Movimentacao_antiga antiga;
    int i, quantidade, formato;

    arq = fopen(ARQUIVO_HISTORICO, "rb");
    if (arq == NULL) {
        return;
    }

    if (fread(&formato, sizeof(int), 1, arq) != 1) {
        fclose(arq);
        return;
    }
    quantidade = formato;
    if (formato == VERSAO_HISTORICO && fread(&quantidade, sizeof(int), 1, arq) != 1) {
        fclose(arq);
        return;
    }
    for (i = 0; i < quantidade; i++) {
        if (formato == VERSAO_HISTORICO) {
            if (fread(&X, sizeof(Movimentacao), 1, arq) != 1) {
                break;
            }
        } else {
            if (fread(&antiga, sizeof(Movimentacao_antiga), 1, arq) != 1) {
                break;
            }
            X.idConta = antiga.idConta;
            memcpy(X.tipo, antiga.tipo, sizeof(X.tipo));
            X.valor = antiga.valor;
            X.saldoApos = antiga.saldoApos;
            X.mes = 0;
            X.ano = 0;
        }
        X.tipo[sizeof(X.tipo) - 1] = '\0';
        Insere_movimentacao(H, X);
    }
    fclose(arq);
}

void Liberar_historico(Lista_enc *H) {
    No_mov *p;
    No_mov *aux;

    p = H->prim;
    while (p != NULL) {
        aux = p;
        p = p->prox;
        free(aux);
    }
    Criar_lista_enc_vazia(H);
}

void Depositar_conta(Lista_est *L, Lista_enc *H, Pilha *P, int id, float valor, Deque_notificacoes *D) {
    int pos;
    if (valor <= 0) {
        printf("\nVALOR INVALIDO PARA DEPOSITO\n");
    } else {
        pos = Buscar_posicao_conta(*L, id);
        if (pos == -1) {
            printf("\nCONTA COM ID %d NAO ENCONTRADA - DEPOSITO\n", id);
        } else {
            L->item[pos].saldo = L->item[pos].saldo + valor;
            Registrar_movimentacao(H, id, "Deposito", valor, L->item[pos].saldo);
            Registrar_pilha_operacao(P, OP_DEPOSITO, id, -1, valor);
            printf("\nDEPOSITO REALIZADO COM SUCESSO\n");
            Exibir_conta(L->item[pos]);
            {
                char mensagem[120];
                snprintf(mensagem, sizeof(mensagem), "Deposito de R$ %.2f na conta %d.", valor, id);
                Registrar_notificacao(D, mensagem);
            }
        }
    }
}

void Registrar_operacao_tabela(Tabela_tarifas *T, int codigo, const char *descricao, float tarifa) {
    if (codigo < 0 || codigo >= MAX_OPERACOES || tarifa < 0.0f) {
        return;
    }
    if (!T->itens[codigo].ativo) {
        T->total++;
    }
    T->itens[codigo].codigo = codigo;
    snprintf(T->itens[codigo].descricao, sizeof(T->itens[codigo].descricao), "%s", descricao);
    T->itens[codigo].tarifa = tarifa;
    T->itens[codigo].ativo = 1;
}

void Inicializar_tabela_tarifas(Tabela_tarifas *T) {
    int i;
    T->total = 0;
    for (i = 0; i < MAX_OPERACOES; i++) {
        T->itens[i].codigo = i;
        T->itens[i].descricao[0] = '\0';
        T->itens[i].tarifa = 0.0f;
        T->itens[i].ativo = 0;
    }

    Registrar_operacao_tabela(T, 1, "Saque em Terminal", 2.50f);
    Registrar_operacao_tabela(T, 2, "Emissao de Extrato", 1.50f);
    Registrar_operacao_tabela(T, 3, "Emissao de Cheque", 8.00f);
    Registrar_operacao_tabela(T, 4, "Transferencia / TED", 10.00f);
    Registrar_operacao_tabela(T, 5, "Pagamento de Boleto", 0.00f);
}

/* Busca direta em O(1): o codigo numerico indexa diretamente o vetor. */
int Buscar_tarifa_direta(Tabela_tarifas T, int codigo, Operacao_tarifa *op) {
    if (codigo < 0 || codigo >= MAX_OPERACOES) {
        return 0;
    }
    if (!T.itens[codigo].ativo) {
        return 0;
    }
    if (op != NULL) {
        *op = T.itens[codigo];
    }
    return 1;
}

void Exibir_operacao_tarifa(Operacao_tarifa op) {
    printf("  [%d] %-32s | Tarifa: R$ %.2f\n", op.codigo, op.descricao, op.tarifa);
}

void Exibir_tabela_tarifas(Tabela_tarifas T) {
    int i;
    if (T.total == 0) {
        printf("\nNENHUMA OPERACAO CADASTRADA NA TABELA DE TARIFAS\n");
        return;
    }
    printf("\n===== TABELA DE TARIFAS E CODIGOS DE OPERACAO (%d) =====\n", T.total);
    for (i = 0; i < MAX_OPERACOES; i++) {
        if (T.itens[i].ativo) {
            Exibir_operacao_tarifa(T.itens[i]);
        }
    }
    printf("=========================================================\n");
}

void Cadastrar_ou_atualizar_tarifa(Tabela_tarifas *T) {
    int codigo;
    float tarifa;
    char descricao[40];
    Operacao_tarifa atual;

    printf("\nEntre com o codigo da operacao (0 a %d): ", MAX_OPERACOES - 1);
    if (scanf("%d", &codigo) != 1) {
        Limpar_buffer();
        printf("\nCODIGO INVALIDO\n");
        return;
    }
    Limpar_buffer();

    if (codigo < 0 || codigo >= MAX_OPERACOES) {
        printf("\nCODIGO FORA DA FAIXA PERMITIDA (0 a %d)\n", MAX_OPERACOES - 1);
        return;
    }

    if (Buscar_tarifa_direta(*T, codigo, &atual)) {
        printf("\nOperacao atual:\n");
        Exibir_operacao_tarifa(atual);
        snprintf(descricao, sizeof(descricao), "%s", atual.descricao);
    } else {
        printf("Entre com a descricao da nova operacao: ");
        fgets(descricao, sizeof(descricao), stdin);
        Remover_quebra_linha(descricao);
    }

    printf("Entre com o valor da tarifa (R$): ");
    if (scanf("%f", &tarifa) != 1 || tarifa < 0.0f) {
        Limpar_buffer();
        printf("\nVALOR DE TARIFA INVALIDO\n");
        return;
    }
    Limpar_buffer();

    Registrar_operacao_tabela(T, codigo, descricao, tarifa);
    printf("\nTABELA DE TARIFAS ATUALIZADA COM SUCESSO:\n");
    Exibir_operacao_tarifa(T->itens[codigo]);
}

void Cobrar_tarifa_conta(Tabela_tarifas T, Lista_est *L, Lista_enc *H, int id_conta, int codigo,
                         Deque_notificacoes *D) {
    Operacao_tarifa op;
    int pos;
    char tipo_mov[30];

    if (!Buscar_tarifa_direta(T, codigo, &op)) {
        printf("\nOPERACAO COM CODIGO %d NAO ENCONTRADA NA TABELA\n", codigo);
        return;
    }

    pos = Buscar_posicao_conta(*L, id_conta);
    if (pos == -1) {
        printf("\nCONTA COM ID %d NAO ENCONTRADA - COBRANCA DE TARIFA\n", id_conta);
        return;
    }

    if (op.tarifa > L->item[pos].saldo) {
        printf("\nSALDO INSUFICIENTE PARA COBRAR TARIFA (R$ %.2f) - SALDO ATUAL: R$ %.2f\n",
               op.tarifa, L->item[pos].saldo);
        return;
    }

    L->item[pos].saldo -= op.tarifa;
    snprintf(tipo_mov, sizeof(tipo_mov), "Tarifa: %.21s", op.descricao);
    Registrar_movimentacao(H, id_conta, tipo_mov, op.tarifa, L->item[pos].saldo);
    printf("\nTARIFA APLICADA COM SUCESSO\n");
    Exibir_operacao_tarifa(op);
    Exibir_conta(L->item[pos]);
    {
        char mensagem[120];
        snprintf(mensagem, sizeof(mensagem), "Tarifa de R$ %.2f aplicada na conta %d.", op.tarifa, id_conta);
        Registrar_notificacao(D, mensagem);
    }
}

void Menu_tabela_tarifas(Tabela_tarifas *T, Lista_est *L, Lista_enc *H, Deque_notificacoes *D) {
    int op, codigo, id_conta;
    Operacao_tarifa encontrada;

    do {
        printf("+==========================================================+\n");
        printf("|         9. TABELA DE TARIFAS E CODIGOS [VETOR O(1)]      |\n");
        printf("+==========================================================+\n");
        printf("|  [1] Consultar tarifa por codigo (Busca direta O(1))     |\n");
        printf("|  [2] Listar todas as operacoes e tarifas                 |\n");
        printf("|  [3] Cadastrar ou atualizar tarifa por codigo            |\n");
        printf("|  [4] Aplicar cobranca de tarifa em uma conta             |\n");
        printf("+----------------------------------------------------------+\n");
        printf("|  [0] Voltar ao menu principal                            |\n");
        printf("+==========================================================+\n");
        printf("Opcao: ");
        if (scanf("%d", &op) != 1) {
            op = -1;
        }
        Limpar_buffer();

        switch (op) {
            case 1:
                printf("\nEntre com o codigo da operacao (0 a %d): ", MAX_OPERACOES - 1);
                if (scanf("%d", &codigo) != 1) {
                    Limpar_buffer();
                    printf("\nCODIGO INVALIDO\n");
                } else {
                    Limpar_buffer();
                    if (Buscar_tarifa_direta(*T, codigo, &encontrada)) {
                        printf("\nOPERACAO ENCONTRADA EM O(1):\n");
                        Exibir_operacao_tarifa(encontrada);
                    } else {
                        printf("\nCODIGO %d NAO CADASTRADO NA TABELA\n", codigo);
                    }
                }
                Pausar_tela();
                break;
            case 2:
                Exibir_tabela_tarifas(*T);
                Pausar_tela();
                break;
            case 3:
                Cadastrar_ou_atualizar_tarifa(T);
                Pausar_tela();
                break;
            case 4:
                printf("\nEntre com o ID da conta: ");
                if (scanf("%d", &id_conta) != 1) {
                    Limpar_buffer();
                    printf("\nID INVALIDO\n");
                    Pausar_tela();
                    break;
                }
                Limpar_buffer();
                printf("Entre com o codigo da operacao (0 a %d): ", MAX_OPERACOES - 1);
                if (scanf("%d", &codigo) != 1) {
                    Limpar_buffer();
                    printf("\nCODIGO INVALIDO\n");
                } else {
                    Limpar_buffer();
                    Cobrar_tarifa_conta(*T, L, H, id_conta, codigo, D);
                }
                Pausar_tela();
                break;
            case 0:
                Espacar_tela();
                break;
            default:
                printf("\nENTRE COM A OPCAO CORRETA\n");
                Pausar_tela();
                break;
        }
    } while (op != 0);
}

void Sacar_conta(Lista_est *L, Tabela_tarifas T, Lista_enc *H, Pilha *P, int id, float valor,
                 Deque_notificacoes *D) {
    int pos;
    Operacao_tarifa op_saque;
    float tarifa = 0.0f;
    float total_debito;

    if (valor <= 0) {
        printf("\nVALOR INVALIDO PARA SAQUE\n");
        return;
    }

    pos = Buscar_posicao_conta(*L, id);
    if (pos == -1) {
        printf("\nCONTA COM ID %d NAO ENCONTRADA - SAQUE\n", id);
        return;
    }

    if (Buscar_tarifa_direta(T, CODIGO_OP_SAQUE, &op_saque)) {
        tarifa = op_saque.tarifa;
    }
    total_debito = valor + tarifa;

    if (total_debito > L->item[pos].saldo) {
        printf("\nSALDO INSUFICIENTE - SAQUE R$ %.2f + TARIFA R$ %.2f = R$ %.2f\n",
               valor, tarifa, total_debito);
        printf("SALDO ATUAL: R$ %.2f\n", L->item[pos].saldo);
        return;
    }

    L->item[pos].saldo = L->item[pos].saldo - valor;
    Registrar_movimentacao(H, id, "Saque", valor, L->item[pos].saldo);
    if (tarifa > 0.0f) {
        L->item[pos].saldo = L->item[pos].saldo - tarifa;
        Registrar_movimentacao(H, id, "Tarifa de Saque", tarifa, L->item[pos].saldo);
    }
    Registrar_pilha_operacao(P, OP_SAQUE, id, -1, total_debito);
    printf("\nSAQUE REALIZADO COM SUCESSO\n");
    printf("Valor sacado   : R$ %.2f\n", valor);
    printf("Tarifa (Cod %d) : R$ %.2f\n", CODIGO_OP_SAQUE, tarifa);
    printf("Total debitado : R$ %.2f\n", total_debito);
    Exibir_conta(L->item[pos]);
    {
        char mensagem[120];
        snprintf(mensagem, sizeof(mensagem), "Saque de R$ %.2f na conta %d; tarifa R$ %.2f.",
                 valor, id, tarifa);
        Registrar_notificacao(D, mensagem);
    }
}

void Menu_deposito_saque(Lista_est *L, Tabela_tarifas T, Lista_enc *H, Pilha *P, Deque_notificacoes *D) {
    int op, id;
    float valor;

    do {
        printf("+==========================================================+\n");
        printf("|                2. DEPOSITO E SAQUE [VETOR]               |\n");
        printf("+==========================================================+\n");
        printf("|  [1] Depositar em uma conta                              |\n");
        printf("|  [2] Sacar de uma conta                                  |\n");
        printf("|  [3] Consultar saldo por ID                              |\n");
        printf("+----------------------------------------------------------+\n");
        printf("|  [0] Voltar ao menu principal                            |\n");
        printf("+==========================================================+\n");
        printf("Opcao: ");
        if (scanf("%d", &op) != 1) {
            op = -1;
        }
        Limpar_buffer();

        switch (op) {
            case 1:
                printf("\nEntre com o ID da conta para deposito: ");
                scanf("%d", &id);
                Limpar_buffer();
                printf("Entre com o valor do deposito: ");
                scanf("%f", &valor);
                Limpar_buffer();
                Depositar_conta(L, H, P, id, valor, D);
                Pausar_tela();
                break;
            case 2:
                printf("\nEntre com o ID da conta para saque: ");
                scanf("%d", &id);
                Limpar_buffer();
                printf("Entre com o valor do saque: ");
                scanf("%f", &valor);
                Limpar_buffer();
                Sacar_conta(L, T, H, P, id, valor, D);
                Pausar_tela();
                break;
            case 3:
                printf("\nEntre com o ID da conta para consultar: ");
                scanf("%d", &id);
                Limpar_buffer();
                Consultar_conta_lista(*L, id);
                Pausar_tela();
                break;
            case 0:
                Espacar_tela();
                break;
            default:
                printf("\nENTRE COM A OPCAO CORRETA\n");
                Pausar_tela();
                break;
        }
    } while (op != 0);
}

void Menu_transferencia_pix() {
    printf("\n+==========================================================+\n");
    printf("|              3. TRANSFERENCIA / PIX [VETOR]              |\n");
    printf("+==========================================================+\n");
    printf("\nFuncionalidade ainda nao implementada.\n");
    Pausar_tela();
}

void Menu_extrato_historico(Lista_enc *H) {
    int id;

    printf("\n+==========================================================+\n");
    printf("|        4. EXTRATO E HISTORICO [LISTA ENCADEADA]          |\n");
    printf("+==========================================================+\n");

    printf("\nEntre com o ID da conta: ");
    scanf("%d", &id);
    Limpar_buffer();
    Exibir_extrato(*H, id);
    Pausar_tela();
}

void Exibir_operacao_pilha(Operacao X) {
    printf("----------------------------------------------------------\n");
    if (X.tipo == OP_DEPOSITO) {
        printf("Tipo          : DEPOSITO\n");
        printf("Conta         : %d\n", X.id_origem);
    } else if (X.tipo == OP_SAQUE) {
        printf("Tipo          : SAQUE\n");
        printf("Conta         : %d\n", X.id_origem);
    } else if (X.tipo == OP_TRANSFERENCIA) {
        printf("Tipo          : TRANSFERENCIA\n");
        printf("Conta origem  : %d\n", X.id_origem);
        printf("Conta destino : %d\n", X.id_destino);
    }
    printf("Valor         : R$ %.2f\n", X.valor);
    printf("----------------------------------------------------------\n");
}

void Desfazer_ultima_operacao(Pilha *P, Lista_est *L, Lista_enc *H) {
    Operacao op;
    int pos_orig, pos_dest;

    if (Verifica_pilha_vazia(*P)) {
        printf("\nNENHUMA OPERACAO PARA DESFAZER - PILHA VAZIA\n");
        return;
    }
    op = P->topo->item;

    if (op.tipo == OP_DEPOSITO) {
        pos_orig = Buscar_posicao_conta(*L, op.id_origem);
        if (pos_orig == -1) {
            printf("\nCONTA %d NAO ENCONTRADA PARA DESFAZER DEPOSITO\n", op.id_origem);
            return;
        }
        if (L->item[pos_orig].saldo < op.valor) {
            printf("\nSALDO INSUFICIENTE NA CONTA %d PARA ESTORNAR DEPOSITO DE R$ %.2f\n",
                   op.id_origem, op.valor);
            return;
        }
        L->item[pos_orig].saldo = L->item[pos_orig].saldo - op.valor;
        Registrar_movimentacao(H, op.id_origem, "Estorno de Deposito", op.valor, L->item[pos_orig].saldo);
        printf("\nDEPOSITO DESFEITO COM SUCESSO\n");
        Exibir_operacao_pilha(op);
        Exibir_conta(L->item[pos_orig]);
    } else if (op.tipo == OP_SAQUE) {
        pos_orig = Buscar_posicao_conta(*L, op.id_origem);
        if (pos_orig == -1) {
            printf("\nCONTA %d NAO ENCONTRADA PARA DESFAZER SAQUE\n", op.id_origem);
            return;
        }
        L->item[pos_orig].saldo = L->item[pos_orig].saldo + op.valor;
        Registrar_movimentacao(H, op.id_origem, "Estorno de Saque", op.valor, L->item[pos_orig].saldo);
        printf("\nSAQUE DESFEITO COM SUCESSO (VALOR ESTORNADO)\n");
        Exibir_operacao_pilha(op);
        Exibir_conta(L->item[pos_orig]);
    } else if (op.tipo == OP_TRANSFERENCIA) {
        pos_orig = Buscar_posicao_conta(*L, op.id_origem);
        pos_dest = Buscar_posicao_conta(*L, op.id_destino);
        if (pos_orig == -1 || pos_dest == -1) {
            printf("\nCONTA ORIGEM OU DESTINO NAO ENCONTRADA PARA DESFAZER TRANSFERENCIA\n");
            return;
        }
        if (L->item[pos_dest].saldo < op.valor) {
            printf("\nSALDO INSUFICIENTE NA CONTA %d PARA ESTORNAR TRANSFERENCIA\n",
                   op.id_destino);
            return;
        }
        L->item[pos_dest].saldo = L->item[pos_dest].saldo - op.valor;
        L->item[pos_orig].saldo = L->item[pos_orig].saldo + op.valor;
        Registrar_movimentacao(H, op.id_destino, "Estorno Transferencia Saida", op.valor, L->item[pos_dest].saldo);
        Registrar_movimentacao(H, op.id_origem, "Estorno Transferencia Entrada", op.valor, L->item[pos_orig].saldo);
        printf("\nTRANSFERENCIA DESFEITA COM SUCESSO\n");
        Exibir_operacao_pilha(op);
        Exibir_conta(L->item[pos_orig]);
        Exibir_conta(L->item[pos_dest]);
    }
    Desempilhar_operacao(P, &op);
}

void Menu_desfazer_operacao(Pilha *P, Lista_est *L, Lista_enc *H) {
    int op;

    do {
        printf("+==========================================================+\n");
        printf("|       5. DESFAZER ULTIMA OPERACAO (UNDO) [PILHA]         |\n");
        printf("+==========================================================+\n");
        printf("|  [1] Desfazer ultima operacao                            |\n");
        printf("|  [2] Consultar operacao no topo da pilha                 |\n");
        printf("+----------------------------------------------------------+\n");
        printf("|  [0] Voltar ao menu principal                            |\n");
        printf("+==========================================================+\n");
        printf("Opcao: ");
        if (scanf("%d", &op) != 1) {
            op = -1;
        }
        Limpar_buffer();

        switch (op) {
            case 1:
                Desfazer_ultima_operacao(P, L, H);
                Pausar_tela();
                break;
            case 2:
                if (Verifica_pilha_vazia(*P)) {
                    printf("\nPILHA VAZIA - NENHUMA OPERACAO REGISTRADA\n");
                } else {
                    printf("\nOPERACAO NO TOPO DA PILHA:\n");
                    Exibir_operacao_pilha(P->topo->item);
                }
                Pausar_tela();
                break;
            case 0:
                Espacar_tela();
                break;
            default:
                printf("\nENTRE COM A OPCAO CORRETA\n");
                Pausar_tela();
                break;
        }
    } while (op != 0);
}

void Criar_fila_vazia(Fila_boletos *F) {
    F->inicio = NULL;
    F->fim = NULL;
    F->tam = 0;
}

int Verifica_fila_vazia(Fila_boletos F) {
    return (F.inicio == NULL);
}

int Enfileirar_boleto(Fila_boletos *F, Boleto B) {
    No_boleto *novo = (No_boleto *)malloc(sizeof(No_boleto));
    if (novo == NULL) {
        printf("\nERRO DE ALOCACAO DE MEMORIA - ENFILEIRAR BOLETO\n");
        return 0;
    }
    novo->dado = B;
    novo->prox = NULL;

    if (Verifica_fila_vazia(*F)) {
        F->inicio = novo;
    } else {
        F->fim->prox = novo;
    }
    F->fim = novo;
    F->tam++;
    return 1;
}

int Desenfileirar_boleto(Fila_boletos *F, Boleto *B) {
    No_boleto *removido;
    if (Verifica_fila_vazia(*F)) {
        return 0;
    }
    removido = F->inicio;
    if (B != NULL) {
        *B = removido->dado;
    }
    F->inicio = removido->prox;
    if (F->inicio == NULL) {
        F->fim = NULL;
    }
    free(removido);
    F->tam--;
    return 1;
}

void Liberar_fila_boletos(Fila_boletos *F) {
    while (!Verifica_fila_vazia(*F)) {
        Desenfileirar_boleto(F, NULL);
    }
}

int Ler_boleto(Boleto *B) {
    printf("\nCADASTRO DE TITULO / BOLETO NA FILA\n");
    printf("Entre com o codigo do boleto: ");
    if (scanf("%d", &B->codigo_boleto) != 1) {
        Limpar_buffer();
        printf("\nCODIGO DO BOLETO INVALIDO\n");
        return 0;
    }
    Limpar_buffer();

    printf("Entre com o ID da conta pagadora: ");
    if (scanf("%d", &B->id_conta) != 1) {
        Limpar_buffer();
        printf("\nID DA CONTA INVALIDO\n");
        return 0;
    }
    Limpar_buffer();

    printf("Entre com o nome do cedente/beneficiario: ");
    fgets(B->cedente, sizeof(B->cedente), stdin);
    Remover_quebra_linha(B->cedente);

    printf("Entre com o valor do boleto (R$): ");
    if (scanf("%f", &B->valor) != 1 || B->valor <= 0.0f) {
        Limpar_buffer();
        printf("\nVALOR DO BOLETO INVALIDO\n");
        return 0;
    }
    Limpar_buffer();

    return 1;
}

void Exibir_boleto(Boleto B, int ordem) {
    printf("  [%d] Boleto #%d | Conta Pagadora: %d | Cedente: %-20s | R$ %.2f\n",
           ordem, B.codigo_boleto, B.id_conta, B.cedente, B.valor);
}

void Exibir_fila_boletos(Fila_boletos F) {
    No_boleto *atual;
    int ordem = 1;

    if (Verifica_fila_vazia(F)) {
        printf("\nA FILA DE COMPENSACAO NOTURNA ESTA VAZIA\n");
        return;
    }

    printf("\n==== FILA DE TITULOS E BOLETOS PENDENTES (%d) [FIFO] ====\n", F.tam);
    atual = F.inicio;
    while (atual != NULL) {
        Exibir_boleto(atual->dado, ordem);
        atual = atual->prox;
        ordem++;
    }
    printf("=========================================================\n");
}

void Consultar_proximo_boleto(Fila_boletos F) {
    if (Verifica_fila_vazia(F)) {
        printf("\nA FILA DE COMPENSACAO NOTURNA ESTA VAZIA\n");
        return;
    }
    printf("\nPROXIMO TITULO A SER LIQUIDADO (FRENTE DA FILA):\n");
    Exibir_boleto(F.inicio->dado, 1);
}

void Processar_compensacao_noturna(Fila_boletos *F, Lista_est *L, Lista_enc *H,
                                   Deque_notificacoes *D) {
    Boleto atual;
    int pos;
    int ordem = 0;
    int liquidados = 0;
    int rejeitados = 0;
    float total_liquidado = 0.0f;
    char mensagem[120];

    if (Verifica_fila_vazia(*F)) {
        printf("\nNENHUM TITULO NA FILA PARA COMPENSACAO NOTURNA\n");
        return;
    }

    printf("\n======= INICIANDO COMPENSACAO NOTURNA EM LOTE (FIFO) =======\n");
    while (Desenfileirar_boleto(F, &atual)) {
        ordem++;
        pos = Buscar_posicao_conta(*L, atual.id_conta);
        if (pos == -1) {
            printf("  [%d] Boleto #%d | Conta %d | R$ %.2f -> REJEITADO (Conta inexistente)\n",
                   ordem, atual.codigo_boleto, atual.id_conta, atual.valor);
            rejeitados++;
            snprintf(mensagem, sizeof(mensagem), "Boleto %d rejeitado: conta %d inexistente.",
                     atual.codigo_boleto, atual.id_conta);
            Registrar_notificacao(D, mensagem);
        } else if (atual.valor > L->item[pos].saldo) {
            printf("  [%d] Boleto #%d | Conta %d | R$ %.2f -> REJEITADO (Saldo insuficiente: R$ %.2f)\n",
                   ordem, atual.codigo_boleto, atual.id_conta, atual.valor, L->item[pos].saldo);
            rejeitados++;
            snprintf(mensagem, sizeof(mensagem), "Boleto %d rejeitado: saldo insuficiente na conta %d.",
                     atual.codigo_boleto, atual.id_conta);
            Registrar_notificacao(D, mensagem);
        } else {
            L->item[pos].saldo -= atual.valor;
            Registrar_movimentacao(H, atual.id_conta, "Compensacao Boleto", atual.valor, L->item[pos].saldo);
            liquidados++;
            total_liquidado += atual.valor;
            printf("  [%d] Boleto #%d | Conta %d (%s) | R$ %.2f -> LIQUIDADO (Novo saldo: R$ %.2f)\n",
                   ordem, atual.codigo_boleto, atual.id_conta, L->item[pos].nome,
                   atual.valor, L->item[pos].saldo);
            snprintf(mensagem, sizeof(mensagem), "Boleto %d pago na conta %d: R$ %.2f.",
                     atual.codigo_boleto, atual.id_conta, atual.valor);
            Registrar_notificacao(D, mensagem);
        }
    }
    printf("------------------------------------------------------------\n");
    printf("Resumo do lote: %d processado(s) | %d liquidado(s) | %d rejeitado(s)\n",
           ordem, liquidados, rejeitados);
    printf("Montante total liquidado: R$ %.2f\n", total_liquidado);
    printf("============================================================\n");
}

void Menu_compensacao_noturna(Fila_boletos *F, Lista_est *L, Lista_enc *H,
                              Deque_notificacoes *D) {
    int op;
    Boleto B;

    do {
        printf("+==========================================================+\n");
        printf("|       6. COMPENSACAO NOTURNA DE BOLETOS [FILA FIFO]      |\n");
        printf("+==========================================================+\n");
        printf("|  [1] Receber / Enfileirar titulo ou boleto               |\n");
        printf("|  [2] Listar fila de titulos pendentes (ordem FIFO)       |\n");
        printf("|  [3] Consultar proximo titulo da fila                    |\n");
        printf("|  [4] Executar compensacao noturna em lote                |\n");
        printf("+----------------------------------------------------------+\n");
        printf("|  [0] Voltar ao menu principal                            |\n");
        printf("+==========================================================+\n");
        printf("Opcao: ");
        if (scanf("%d", &op) != 1) {
            op = -1;
        }
        Limpar_buffer();

        switch (op) {
            case 1:
                if (Ler_boleto(&B)) {
                    if (Enfileirar_boleto(F, B)) {
                        printf("\nBOLETO #%d ENFILEIRADO COM SUCESSO (Posicao na fila: %d)\n",
                               B.codigo_boleto, F->tam);
                    }
                }
                Pausar_tela();
                break;
            case 2:
                Exibir_fila_boletos(*F);
                Pausar_tela();
                break;
            case 3:
                Consultar_proximo_boleto(*F);
                Pausar_tela();
                break;
            case 4:
                Processar_compensacao_noturna(F, L, H, D);
                Pausar_tela();
                break;
            case 0:
                Espacar_tela();
                break;
            default:
                printf("\nENTRE COM A OPCAO CORRETA\n");
                Pausar_tela();
                break;
        }
    } while (op != 0);
}

void Exibir_notificacoes(Deque_notificacoes D) {
    No_notificacao *atual;
    int ordem = 1;
    if (Verifica_deque_vazia(D)) {
        printf("\nNAO HA NOTIFICACOES\n");
        return;
    }
    printf("\n===== NOTIFICACOES (%d) - MAIS RECENTES PRIMEIRO =====\n", D.tam);
    atual = D.inicio;
    while (atual != NULL) {
        printf("  [%d] %s\n", ordem, atual->dado.mensagem);
        atual = atual->prox;
        ordem++;
    }
    printf("======================================================\n");
}

void Consultar_notificacao_recente(Deque_notificacoes D) {
    if (Verifica_deque_vazia(D)) {
        printf("\nNAO HA NOTIFICACOES\n");
        return;
    }
    printf("\nNOTIFICACAO MAIS RECENTE: %s\n", D.inicio->dado.mensagem);
}

void Dispensar_notificacao(Deque_notificacoes *D, int mais_recente) {
    Notificacao N;
    int removida;
    if (mais_recente) {
        removida = Remover_inicio_deque(D, &N);
    } else {
        removida = Remover_fim_deque(D, &N);
    }
    if (removida) {
        printf("\nNOTIFICACAO DISPENSADA: %s\n", N.mensagem);
    } else {
        printf("\nNAO HA NOTIFICACOES PARA DISPENSAR\n");
    }
}

void Menu_notificacoes(Deque_notificacoes *D) {
    int op;
    do {
        printf("+==========================================================+\n");
        printf("|              7. NOTIFICACOES DO APP [DEQUE]              |\n");
        printf("+==========================================================+\n");
        printf("|  [1] Listar notificacoes (mais recentes primeiro)        |\n");
        printf("|  [2] Consultar notificacao mais recente                  |\n");
        printf("|  [3] Dispensar notificacao mais recente                  |\n");
        printf("|  [4] Dispensar notificacao mais antiga                   |\n");
        printf("|  [5] Limpar todas as notificacoes                        |\n");
        printf("+----------------------------------------------------------+\n");
        printf("|  [0] Voltar ao menu principal                            |\n");
        printf("+==========================================================+\n");
        printf("Opcao: ");
        if (scanf("%d", &op) != 1) {
            op = -1;
        }
        Limpar_buffer();
        switch (op) {
            case 1:
                Exibir_notificacoes(*D);
                Pausar_tela();
                break;
            case 2:
                Consultar_notificacao_recente(*D);
                Pausar_tela();
                break;
            case 3:
                Dispensar_notificacao(D, 1);
                Pausar_tela();
                break;
            case 4:
                Dispensar_notificacao(D, 0);
                Pausar_tela();
                break;
            case 5:
                if (D->tam == 0) {
                    printf("\nNAO HA NOTIFICACOES PARA LIMPAR\n");
                } else {
                    printf("\n%d NOTIFICACAO(ES) REMOVIDA(S)\n", D->tam);
                    Limpar_deque_notificacoes(D);
                }
                Pausar_tela();
                break;
            case 0:
                Espacar_tela();
                break;
            default:
                printf("\nENTRE COM A OPCAO CORRETA\n");
                Pausar_tela();
                break;
        }
    } while (op != 0);
}

void Menu_relatorio_gastos(Lista_enc H) {
    float gastos[MESES][2] = {{0}};
    float total = 0.0f;
    No_mov *p;
    int id, ano, i, sem_data = 0;

    printf("\n+==========================================================+\n");
    printf("|            8. RELATORIO DE GASTOS [MATRIZ]               |\n");
    printf("+==========================================================+\n");
    printf("\nEntre com o ID da conta: ");
    if (scanf("%d", &id) != 1) {
        Limpar_buffer();
        printf("\nID INVALIDO\n");
        Pausar_tela();
        return;
    }
    Limpar_buffer();
    printf("Entre com o ano: ");
    if (scanf("%d", &ano) != 1 || ano <= 0) {
        Limpar_buffer();
        printf("\nANO INVALIDO\n");
        Pausar_tela();
        return;
    }
    Limpar_buffer();

    for (p = H.prim; p != NULL; p = p->prox) {
        if (p->item.idConta != id) {
            continue;
        }
        if (p->item.mes < 1 || p->item.mes > MESES || p->item.ano <= 0) {
            sem_data++;
            continue;
        }
        if (p->item.ano != ano) {
            continue;
        }
        i = p->item.mes - 1;
        if (strcmp(p->item.tipo, "Saque") == 0 ||
            strcmp(p->item.tipo, "Tarifa de Saque") == 0 ||
            strncmp(p->item.tipo, "Tarifa: ", 8) == 0 ||
            strcmp(p->item.tipo, "Compensacao Boleto") == 0) {
            gastos[i][0] += p->item.valor;
        } else if (strcmp(p->item.tipo, "Estorno de Saque") == 0) {
            gastos[i][1] += p->item.valor;
        }
    }

    printf("\nGASTOS POR MES - CONTA %d - ANO %d\n", id, ano);
    printf("Mes       Gastos (R$)    Estornos (R$)    Liquido (R$)\n");
    for (i = 0; i < MESES; i++) {
        printf("%02d        %10.2f       %10.2f      %10.2f\n",
               i + 1, gastos[i][0], gastos[i][1], gastos[i][0] - gastos[i][1]);
        total += gastos[i][0] - gastos[i][1];
    }
    printf("Total liquido do ano: R$ %.2f\n", total);
    printf("Saques, tarifas e boletos pagos; estornos no mes em que ocorreram.\n");
    if (sem_data > 0) {
        printf("AVISO: %d movimentacao(oes) sem data fora do relatorio.\n", sem_data);
    }
    Pausar_tela();
}

void Menu_principal() {
    printf("+==========================================================+\n");
    printf("|                BANCO MASTER - MENU PRINCIPAL             |\n");
    printf("|            Sistema Bancario Simplificado (AED1)          |\n");
    printf("+==========================================================+\n");
    printf("|  [1] Cadastro de Contas                  (Vetor)         |\n");
    printf("|  [2] Deposito e Saque                    (Vetor)         |\n");
    printf("|  [3] Transferencia entre Contas / Pix    (Vetor)         |\n");
    printf("|  [4] Extrato / Historico de Transacoes   (Lista)         |\n");
    printf("|  [5] Desfazer Ultima Operacao (Undo)     (Pilha)         |\n");
    printf("|  [6] Compensacao Noturna de Boletos      (Fila)          |\n");
    printf("|  [7] Notificacoes do App                 (Deque)         |\n");
    printf("|  [8] Relatorio de Gastos por Mes         (Matriz)        |\n");
    printf("|  [9] Tabela de Tarifas e Codigos         (Vetor O(1))    |\n");
    printf("+----------------------------------------------------------+\n");
    printf("|  [0] Sair                                                |\n");
    printf("+==========================================================+\n");
    printf("Escolha uma opcao: ");
}

int main() {
    Lista_est L;
    Lista_enc H;
    Tabela_tarifas T;
    Fila_boletos F;
    Deque_notificacoes D;
    Pilha P;
    int op;

    Criar_Lista_vazia(&L);
    Criar_lista_enc_vazia(&H);
    Carregar_historico(&H);
    Inicializar_tabela_tarifas(&T);
    Criar_fila_vazia(&F);
    Criar_deque_vazia(&D);
    Criar_pilha_vazia(&P);

    do {
        Menu_principal();
        if (scanf("%d", &op) != 1) {
            op = -1;
        }
        Limpar_buffer();

        switch (op) {
            case 1:
                Menu_cadastro_contas(&L, &D);
                break;
            case 2:
                Menu_deposito_saque(&L, T, &H, &P, &D);
                break;
            case 3:
                Menu_transferencia_pix();
                break;
            case 4:
                Menu_extrato_historico(&H);
                break;
            case 5:
                Menu_desfazer_operacao(&P, &L, &H);
                break;
            case 6:
                Menu_compensacao_noturna(&F, &L, &H, &D);
                break;
            case 7:
                Menu_notificacoes(&D);
                break;
            case 8:
                Menu_relatorio_gastos(H);
                break;
            case 9:
                Menu_tabela_tarifas(&T, &L, &H, &D);
                break;
            case 0:
                printf("\nOBRIGADO POR UTILIZAR O BANCO MASTER\n");
                break;
            default:
                printf("\nENTRE COM A OPCAO CORRETA\n");
                Pausar_tela();
                break;
        }
    } while (op != 0);

    Salvar_historico(H);
    Liberar_historico(&H);
    Liberar_fila_boletos(&F);
    Liberar_deque_notificacoes(&D);
    Liberar_pilha(&P);
    return 0;
}
