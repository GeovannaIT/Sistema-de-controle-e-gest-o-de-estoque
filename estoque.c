#include <stdio.h>

#define MAX 10000
#define TAM_NOME 50

int codigo[MAX], quantidade[MAX];
char nome[MAX][TAM_NOME];
float preco[MAX];

int codigoMov[MAX], quantidadeMov[MAX];
char nomeMov[MAX][TAM_NOME];
char tipoMov[MAX][TAM_NOME];
char descricaoMov[MAX][TAM_NOME];

void menu(void) {
    printf("\n===== CONTROLE DE ESTOQUE =====\n");
    printf("1 - Cadastrar produto\n");
    printf("2 - Listar produtos\n");
    printf("3 - Atualizar quantidade\n");
    printf("4 - Registrar venda\n");
    printf("5 - Historico de movimentacoes\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");
}

void exibirProduto(int codigo, char nome[], int quantidade, float preco) {
    printf("\nCodigo: %d\n", codigo);
    printf("Nome: %s\n", nome);
    printf("Quantidade: %d\n", quantidade);
    printf("Preco: R$ %.2f\n", preco);
}

int buscarProduto(int codigo[], int total, int cod) {
    int i;

    for (i = 0; i < total; i++) {
        if (codigo[i] == cod) {
            return i;
        }
    }

    return -1;
}

void cadastrar(int codigo[], char nome[][TAM_NOME], int quantidade[], float preco[], int *total) {
    int cod, qtd;

    if (*total >= MAX) {
        printf("\nEstoque cheio!\n");
        return;
    }
    printf("\nCodigo: ");
    scanf("%d", &cod);

    if (buscarProduto(codigo, *total, cod) != -1) {
        printf("\nCodigo ja cadastrado!\n");
        return;
    }
    printf("Nome: ");
    scanf(" %49[^\n]", nome[*total]);

    printf("Quantidade: ");
    scanf("%d", &qtd);

    printf("Preco unitario: R$ ");
    scanf("%f", &preco[*total]);

    if (qtd < 0 || preco[*total] < 0) {
        printf("\nQuantidade e preco nao podem ser negativos.\n");
        return;
    }
    codigo[*total] = cod;
    quantidade[*total] = qtd;
    (*total)++;
    printf("\nProduto cadastrado!\n");
}

void listar(int codigo[], char nome[][TAM_NOME], int quantidade[], float preco[], int total) {
    int i;
    float valorProduto;
    float valorTotal = 0;
    if (total == 0) {
        printf("\nEstoque vazio!\n");
        return;
    }
    printf("\n===== PRODUTOS EM ESTOQUE =====\n");
    for (i = 0; i < total; i++) {
        valorProduto = quantidade[i] * preco[i];
        valorTotal += valorProduto;
           
        exibirProduto(codigo[i], nome[i], quantidade[i], preco[i]);
        printf("Valor no estoque: R$ %.2f\n", valorProduto);

        if (quantidade[i] <= 500) {
            printf("Alerta: estoque baixo!\n");
        }
        printf("------------------------------\n");
    }
    printf("\nValor total do estoque: R$ %.2f\n", valorTotal);
}

void registrarMovimentacao(int codigoMov[], char nomeMov[][TAM_NOME], char tipoMov[][TAM_NOME], int quantidadeMov[], char descricaoMov[][TAM_NOME], int *totalMov, int codigo, char nome[], char tipo[], int quantidade, char descricao[]) {
    int i = *totalMov;

    if (i >= MAX) {
        printf("\nHistorico cheio; movimentacao nao registrada.\n");
        return;
    }

    codigoMov[i] = codigo;
    snprintf(nomeMov[i], TAM_NOME, "%s", nome);
    snprintf(tipoMov[i], TAM_NOME, "%s", tipo);
    quantidadeMov[i] = quantidade;
    snprintf(descricaoMov[i], TAM_NOME, "%s", descricao);

    (*totalMov)++;
}

void atualizar(int codigo[], char nome[][TAM_NOME], int quantidade[], int total, int codigoMov[], char nomeMov[][TAM_NOME], char tipoMov[][TAM_NOME], int quantidadeMov[], char descricaoMov[][TAM_NOME], int *totalMov) {
    int cod, pos, opcao, qtd;

    if (total == 0) {
        printf("\nEstoque vazio!\n");
        return;
    }

    printf("\nCodigo do produto: ");
    scanf("%d", &cod);

    pos = buscarProduto(codigo, total, cod);

    if (pos == -1) {
        printf("\nProduto nao encontrado!\n");
        return;
    }

    printf("\nProduto: %s\n", nome[pos]);
    printf("Quantidade atual: %d\n", quantidade[pos]);
    printf("1 - Adicionar ao estoque\n");
    printf("2 - Remover do estoque\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &opcao);

    if (opcao != 1 && opcao != 2) {
        printf("\nOpcao invalida!\n");
        return;
    }

    printf("Quantidade: ");
    scanf("%d", &qtd);

    if (qtd <= 0) {
        printf("\nA quantidade deve ser maior que zero.\n");
        return;
    }

    if (opcao == 2 && qtd > quantidade[pos]) {
        printf("\nQuantidade insuficiente em estoque!\n");
        return;
    }
    if (opcao == 1) {
        quantidade[pos] += qtd;
        registrarMovimentacao(
            codigoMov, nomeMov, tipoMov, quantidadeMov, descricaoMov,
            totalMov, codigo[pos], nome[pos], "Entrada", qtd,
            "Adicao ao estoque"
        );
    } else {
        quantidade[pos] -= qtd;
        registrarMovimentacao(
            codigoMov, nomeMov, tipoMov, quantidadeMov, descricaoMov,
            totalMov, codigo[pos], nome[pos], "Saida", qtd,
            "Remocao do estoque"
        );
    }
    printf("\nQuantidade atualizada. Nova quantidade: %d\n", quantidade[pos]);
}

void venda(int codigo[], char nome[][TAM_NOME], int quantidade[], float preco[], int total, int codigoMov[], char nomeMov[][TAM_NOME], char tipoMov[][TAM_NOME], int quantidadeMov[], char descricaoMov[][TAM_NOME], int *totalMov) {
    int cod, qtd, pos;
    float valorVenda;

    if (total == 0) {
        printf("\nEstoque vazio!\n");
        return;
    }

    printf("\nDigite o codigo do produto: ");
    scanf("%d", &cod);

    pos = buscarProduto(codigo, total, cod);

    if (pos == -1) {
        printf("\nProduto nao encontrado!\n");
        return;
    }

    exibirProduto(codigo[pos], nome[pos], quantidade[pos], preco[pos]);

    printf("\nDigite a quantidade: ");
    scanf("%d", &qtd);

    if (qtd <= 0) {
        printf("\nA quantidade deve ser maior que zero.\n");
        return;
    }

    if (qtd > quantidade[pos]) {
        printf("\nNao e possivel realizar a venda: estoque insuficiente.\n");
        return;
    }

    valorVenda = qtd * preco[pos];
    quantidade[pos] -= qtd;

    registrarMovimentacao(
        codigoMov, nomeMov, tipoMov, quantidadeMov, descricaoMov,
        totalMov, codigo[pos], nome[pos], "Venda", qtd,
        "Venda realizada"
    );

    printf("\nValor da venda: R$ %.2f\n", valorVenda);
}

void movimentacao(int codigoMov[], char nomeMov[][TAM_NOME], char tipoMov[][TAM_NOME], int quantidadeMov[], char descricaoMov[][TAM_NOME], int totalMov) {
    int i;

    if (totalMov == 0) {
        printf("\nNenhuma movimentacao registrada.\n");
        return;
    }

    printf("\n========== HISTORICO DE MOVIMENTACOES ==========\n");

    for (i = 0; i < totalMov; i++) {
        printf("\nMovimentacao: %d\n", i + 1);
        printf("Tipo: %s\n", tipoMov[i]);
        printf("Codigo: %d\n", codigoMov[i]);
        printf("Produto: %s\n", nomeMov[i]);
        printf("Quantidade movimentada: %d\n", quantidadeMov[i]);
        printf("Descricao: %s\n", descricaoMov[i]);
        printf("-----------------------------------------------\n");
    }
}

int main() {
    
    int total = 0;
    int totalMov = 0;
    int opcao;

    do {
        menu();
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrar(codigo, nome, quantidade, preco, &total);
                break;
            case 2:
                listar(codigo, nome, quantidade, preco, total);
                break;
            case 3:
                atualizar(codigo, nome, quantidade, total, codigoMov, nomeMov, tipoMov, quantidadeMov, descricaoMov, &totalMov);
                break;
            case 4:
                venda(codigo, nome, quantidade, preco, total, codigoMov, nomeMov, tipoMov, quantidadeMov, descricaoMov, &totalMov);
                break;
            case 5:
                movimentacao(codigoMov, nomeMov, tipoMov, quantidadeMov, descricaoMov, totalMov);
                break;
            case 0:
                printf("\nPrograma fechado.\n");
                break;
            default:
                printf("\nOpcao invalida.\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}