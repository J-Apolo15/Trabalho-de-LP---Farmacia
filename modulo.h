#ifndef MODULO_H
#define MODULO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int   codigo;
    char  nome[40];
    char  laboratorio[40];
    float preco;
    int   estoqueMinimo;
    int   estoqueAtual;
} Remedio;

void inicializarVetor(Remedio *vetor[]);
void limparBuffer();
void cadastrar(Remedio *vetor[], int *quantidade);
void listar(Remedio *vetor[], int quantidade);
void buscar(Remedio *vetor[], int quantidade);
void relatorio(Remedio *vetor[], int quantidade);
void carregarDados(Remedio *vetor[], int *quantidade);
void salvarESair(Remedio *vetor[], int *quantidade);

#endif
