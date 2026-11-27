#include "modulo.h"

int main(void) {
    Remedio *vetor[MAX];
    int quantidade = 0;
    int opcao;

    inicializarVetor(vetor);

    // Carrega os dados automaticamente ao abrir
    carregarDados(vetor, &quantidade);

    do {
        printf("\n=== FARMACIA ===\n");
        printf("1. Cadastrar remedio\n");
        printf("2. Listar todos\n");
        printf("3. Buscar por codigo\n");
        printf("4. Relatorio (estoque baixo)\n");
        printf("5. Salvar e Sair\n");
        printf("Escolha uma opcao: ");

        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1:
                cadastrar(vetor, &quantidade);
                break;
            case 2:
                listar(vetor, quantidade);
                break;
            case 3:
                buscar(vetor, quantidade);
                break;
            case 4:
                relatorio(vetor, quantidade);
                break;
            case 5:
                salvarESair(vetor, &quantidade);
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 5);

    return 0;
}
