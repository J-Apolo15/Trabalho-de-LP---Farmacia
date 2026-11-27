# Sistema Modular com Persistência em C — Controle de Medicamentos em Farmácia

## 1. Identificação da Dupla

- **Aluno 1:** Jean Apolo Passarelli Colombo Gonçalves — RA: 1630482611015
- **Aluno 2:** [Nome completo do parceiro] — RA: [RA do parceiro]

*(Se o trabalho for individual, remova a linha do Aluno 2 e ajuste o texto para singular.)*

---

## 2. Motivo da Escolha do Tema

Escolhemos o **Tema 3: Controle de Medicamentos em Farmácia** porque é um contexto real e fácil de modelar. Todo mundo já foi a uma farmácia e entende a lógica de cadastro de remédios, controle de estoque e alerta de reposição. Além disso, a struct pede campos variados (inteiros, texto, float), e o tema se encaixa perfeitamente: código de barras (int), nome e laboratório (texto), preço (float), estoque mínimo e atual (int).

---

## 3. Relato de Como Atacamos e Modelamos o Problema

### Arquitetura dos Arquivos

Seguimos a estrutura modular exigida pelo PDF, com 3 arquivos principais:

- **`modulo.h`** (Interface): Define a `struct Remedio` com 6 campos, a constante `MAX = 100`, o `typedef`, e os protótipos de todas as funções do TAD.
- **`modulo.c`** (Implementação): Contém o código de todas as funções (`inicializarVetor`, `cadastrar`, `listar`, `buscar`, `relatorio`, `carregarDados`, `salvarESair`).
- **`main.c`** (Aplicação): Contém a função `main()`, o laço principal do menu com `switch-case` e `do..while`, e as chamadas das rotinas do TAD.

### Gerenciamento de Memória

- Definimos `#define MAX 100` no `.h`.
- Usamos um vetor de ponteiros: `Remedio *vetor[MAX]`.
- Ao iniciar, chamamos `inicializarVetor()` para colocar todos os ponteiros em `NULL`.
- Ao cadastrar ou carregar do arquivo, usamos `malloc(sizeof(Remedio))` para alocar apenas os registros que existem.
- Antes de encerrar, percorremos o vetor e chamamos `free()` para cada posição não nula.

### Persistência em Arquivo Texto

- **Carga na inicialização:** Ao abrir o programa, chamamos `carregarDados()` automaticamente. Ela verifica se o `dados.txt` existe (modo `"r"`). Se existir, lê linha por linha com `fgets`, separa os campos com `sscanf` usando `%[^|]` (para aceitar espaços no meio do texto), aloca com `malloc` e guarda no vetor. Se não existir, o sistema inicia vazio sem erro.
- **Gravação:** A função `salvarESair()` percorre o vetor e grava todos os registros no `dados.txt` (modo `"w"`) usando `fprintf` com separador `|`. Depois fecha o arquivo com `fclose()` e libera a memória com `free()`.

### Funcionalidades do Menu

1. **Cadastrar:** Lê dados do teclado, aloca com `malloc`, armazena no vetor.
2. **Listar Todos:** Percorre o vetor e exibe dados de todos os ponteiros não nulos.
3. **Buscar por Código:** Localiza registro por código de barras e imprime detalhes. Permite buscar múltiplos remédios em sequência.
4. **Relatório (Estoque Baixo):** Filtra e exibe medicamentos com `estoqueAtual < estoqueMinimo`.
5. **Salvar e Sair:** Grava no arquivo, libera memória e finaliza.

### Decisões Técnicas

- Usamos `|` (pipe) como separador no arquivo texto em vez de espaço, porque nomes como "Dipirona Sódica" e laboratórios como "Laboratório São Luis" contêm espaços. O `%s` do `scanf`/`sscanf` para no espaço, mas `%[^|]` lê tudo até o pipe.
- Criamos a função `limparBuffer()` para evitar problemas com o buffer do teclado travando o programa após leituras de string.
- A função `carregarDados` é chamada automaticamente no início do `main`, antes do menu, conforme exigido pelo PDF.

---

## 4. Instruções de Compilação e Execução

### No Code::Blocks (Windows)

1. Abra o Code::Blocks.
2. Crie um novo projeto: **File → New → Project → Empty Project**.
3. Nomeie o projeto (ex: `Farmacia`) e escolha a pasta.
4. Adicione os 3 arquivos ao projeto:
   - Clique com botão direito em **Sources → Add files...** → selecione `main.c` e `modulo.c`.
   - Clique com botão direito em **Headers → Add files...** → selecione `modulo.h`.
5. Aperte **F9** para compilar e executar.

### Via Terminal (Linux/Mac)

```bash
gcc -o farmacia main.c modulo.c
./farmacia