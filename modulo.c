#include "modulo.h"

void inicializarVetor(Remedio *vetor[]) {
    for (int i = 0; i < MAX; i++) {
        vetor[i] = NULL;
    }
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void cadastrar(Remedio *vetor[], int *quantidade) {
    if (*quantidade >= MAX) {
        printf("Vetor cheio!\n");
        return;
    }

    Remedio *novo = (Remedio *)malloc(sizeof(Remedio));
    if (novo == NULL) {
        printf("Erro de memoria.\n");
        return;
    }

    printf("Digite o codigo de barras: ");
    scanf("%d", &novo->codigo);
    limparBuffer();

    printf("Digite o nome comercial: ");
    scanf(" %[^\n]", novo->nome);
    limparBuffer();

    printf("Digite o laboratorio: ");
    scanf(" %[^\n]", novo->laboratorio);
    limparBuffer();

    printf("Digite o preco: ");
    scanf("%f", &novo->preco);
    limparBuffer();

    printf("Digite o estoque minimo: ");
    scanf("%d", &novo->estoqueMinimo);
    limparBuffer();

    printf("Digite o estoque atual: ");
    scanf("%d", &novo->estoqueAtual);
    limparBuffer();

    vetor[*quantidade] = novo;
    (*quantidade)++;
    printf("Cadastrado com sucesso!\n");
}

void listar(Remedio *vetor[], int quantidade) {
    if (quantidade == 0) {
        printf("Nenhum remedio cadastrado.\n");
        return;
    }
    for (int i = 0; i < quantidade; i++) {
        if (vetor[i] != NULL) {
            printf("Codigo: %d | Nome: %s | Lab: %s | Preco: R$ %.2f | Estoque: %d/%d\n",
                   vetor[i]->codigo, vetor[i]->nome, vetor[i]->laboratorio,
                   vetor[i]->preco, vetor[i]->estoqueAtual, vetor[i]->estoqueMinimo);
        }
    }
}

void buscar(Remedio *vetor[], int quantidade) {
    int codigoBusca;
    char continuar;
    do {
        int achou = 0;
        printf("\nDigite o codigo do remedio: ");
        scanf("%d", &codigoBusca);
        limparBuffer();

        for (int i = 0; i < quantidade; i++) {
            if (vetor[i] != NULL && vetor[i]->codigo == codigoBusca) {
                printf("\n--- Remedio Encontrado ---\n");
                printf("Codigo: %d\n", vetor[i]->codigo);
                printf("Nome: %s\n", vetor[i]->nome);
                printf("Laboratorio: %s\n", vetor[i]->laboratorio);
                printf("Preco: R$ %.2f\n", vetor[i]->preco);
                printf("Estoque Atual: %d\n", vetor[i]->estoqueAtual);
                printf("Estoque Minimo: %d\n", vetor[i]->estoqueMinimo);
                achou = 1;
                break;
            }
        }

        if (achou == 0) {
            printf("Remedio nao encontrado.\n");
        }

        printf("\nDeseja buscar outro? (s/n): ");
        scanf(" %c", &continuar);
        limparBuffer();
    } while (continuar == 's' || continuar == 'S');
}

void relatorio(Remedio *vetor[], int quantidade) {
    int encontrou = 0;
    printf("\n=== RELATORIO: ESTOQUE BAIXO ===\n");

    for (int i = 0; i < quantidade; i++) {
        if (vetor[i] != NULL) {
            if (vetor[i]->estoqueAtual < vetor[i]->estoqueMinimo) {
                printf("ALERTA: %s (Cod: %d)\n", vetor[i]->nome, vetor[i]->codigo);
                printf("  Laboratorio: %s\n", vetor[i]->laboratorio);
                printf("  Estoque Atual: %d | Minimo exigido: %d\n",
                       vetor[i]->estoqueAtual, vetor[i]->estoqueMinimo);
                encontrou = 1;
            }
        }
    }

    if (encontrou == 0) {
        printf("Todos os remedios estao com estoque adequado.\n");
    }
}

void carregarDados(Remedio *vetor[], int *quantidade) {
    FILE *arquivo = fopen("dados.txt", "r");
    if (arquivo == NULL) {
        printf("Nenhum arquivo de dados encontrado. Iniciando vazio.\n");
        return;
    }

    char linha[200];
    int carregados = 0;

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (*quantidade >= MAX) break;

        int codigo, estMin, estAtual;
        char nome[40], laboratorio[40];
        float preco;

        if (sscanf(linha, "%d|%[^|]|%[^|]|%f|%d|%d",
                   &codigo, nome, laboratorio, &preco, &estMin, &estAtual) == 6) {

            Remedio *novo = (Remedio *)malloc(sizeof(Remedio));
            if (novo != NULL) {
                novo->codigo = codigo;
                strcpy(novo->nome, nome);
                strcpy(novo->laboratorio, laboratorio);
                novo->preco = preco;
                novo->estoqueMinimo = estMin;
                novo->estoqueAtual = estAtual;

                vetor[*quantidade] = novo;
                (*quantidade)++;
                carregados++;
            }
        }
    }

    fclose(arquivo);
    printf("%d remedio(s) carregado(s) automaticamente.\n", carregados);
}

void salvarESair(Remedio *vetor[], int *quantidade) {
    FILE *arquivo = fopen("dados.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para salvamento.\n");
        return;
    }

    for (int i = 0; i < *quantidade; i++) {
        if (vetor[i] != NULL) {
            fprintf(arquivo, "%d|%s|%s|%.2f|%d|%d\n",
                    vetor[i]->codigo, vetor[i]->nome, vetor[i]->laboratorio,
                    vetor[i]->preco, vetor[i]->estoqueMinimo, vetor[i]->estoqueAtual);
        }
    }

    fclose(arquivo);

    for (int i = 0; i < *quantidade; i++) {
        if (vetor[i] != NULL) {
            free(vetor[i]);
            vetor[i] = NULL;
        }
    }

    *quantidade = 0;
    printf("Dados salvos. Memoria liberada. Saindo...\n");
}
