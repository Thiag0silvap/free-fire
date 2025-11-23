/*free_fire.c*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITENS 10
#define MAX_NOME 30
#define MAX_TIPO 20

/* ---------- Tipos de Dados ---------- */

typedef struct {
    char nome[MAX_NOME];
    char tipo[MAX_TIPO];
    int quantidade;
} Item;

/* No para lista encadeada */
typedef struct No {
    Item dados;
    struct No* proximo;
} No;

/* ---------- Contadores para comparacoes de algoritmos ---------- */
long comparacoes_sequencial_vetor = 0;
long comparacoes_sequencial_lista = 0;
long comparacoes_binaria = 0;
long comparacoes_ord = 0;

/* ---------- Funcoes Utilitarias de I/O e Strings ---------- */

// Limpa o buffer de entrada (comum apos scanf)
void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* Le linha inteira e remove \n */
void ler_texto(char* buffer, int tamanho) {
    if (fgets(buffer, tamanho, stdin) != NULL) {
        size_t len = strlen(buffer);
        // Verifica se o ultimo caracter e \n e o remove
        if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
    } else {
        buffer[0] = '\0'; // Garante string vazia em caso de erro
    }
}

// Converte string para minusculas em uma copia temporaria para comparacao
void para_minusculas(const char* src, char* dst, int dst_size) {
    int i = 0;
    // Percorre e converte
    for (; src[i] != '\0' && i < dst_size - 1; ++i) dst[i] = (char)tolower((unsigned char)src[i]);
    dst[i] = '\0';
}

// Compara nomes ignorando maiusculas/minusculas
int comparar_nomes_ci(const char* a, const char* b) {
    char A[MAX_NOME], B[MAX_NOME];
    para_minusculas(a, A, sizeof(A));
    para_minusculas(b, B, sizeof(B));
    return strcmp(A, B);
}

// Troca dois itens (para ser usada na ordenacao)
void trocar_itens(Item* a, Item* b) {
    Item tmp = *a;
    *a = *b;
    *b = tmp;
}

/* ---------- Operacoes sobre o Vetor Estatico ---------- */

void inicializarVetor(Item vetor[], int capacidade_maxima) {
    for (int i = 0; i < capacidade_maxima; ++i) vetor[i].nome[0] = '\0';
}

int tamanhoVetor(Item vetor[], int capacidade_maxima) {
    int contador = 0;
    for (int i = 0; i < capacidade_maxima; ++i)
        if (vetor[i].nome[0] != '\0') contador++;
    return contador;
}

int inserirItemVetor(Item vetor[], int capacidade_maxima, Item item) {
    for (int i = 0; i < capacidade_maxima; ++i) {
        if (vetor[i].nome[0] == '\0') {
            vetor[i] = item;
            return 1; // Sucesso
        }
    }
    return 0; // Vetor cheio
}

// Remove item por nome, deslocando os demais
int removerItemVetor(Item vetor[], int capacidade_maxima, const char* nome) {
    for (int i = 0; i < capacidade_maxima; ++i) {
        if (vetor[i].nome[0] != '\0') {
            comparacoes_sequencial_vetor++;
            if (comparar_nomes_ci(vetor[i].nome, nome) == 0) {
                // Remove e desloca: logica manual de remocao em vetor
                for (int j = i; j < capacidade_maxima-1; ++j) vetor[j] = vetor[j+1];
                vetor[capacidade_maxima-1].nome[0] = '\0'; // Limpa a ultima posicao
                return 1;
            }
        }
    }
    return 0;
}

void listarVetor(Item vetor[], int capacidade_maxima) {
    printf("\n--- Inventario do Vetor (Capacidade: %d) ---\n", capacidade_maxima);
    int encontrou = 0;
    for (int i = 0; i < capacidade_maxima; ++i) {
        if (vetor[i].nome[0] != '\0') {
            printf("[%d] Nome: %s | Tipo: %s | Qtd: %d\n", i, vetor[i].nome, vetor[i].tipo, vetor[i].quantidade);
            encontrou = 1;
        }
    }
    if (!encontrou) printf("(Inventario vazio)\n");
}

/* Busca sequencial por nome no vetor (retorna indice ou -1) */
int buscarSequencialVetor(Item vetor[], int capacidade_maxima, const char* nome) {
    for (int i = 0; i < capacidade_maxima; ++i) {
        if (vetor[i].nome[0] != '\0') {
            comparacoes_sequencial_vetor++;
            if (comparar_nomes_ci(vetor[i].nome, nome) == 0) return i;
        }
    }
    return -1;
}

/* Selection Sort por nome (crescente), conta comparacoes.
   A compactacao e feita antes para garantir que so os itens validos sejam ordenados. */
void selectionSortVetor(Item vetor[], int capacidade_maxima) {
    int qtd_atual = tamanhoVetor(vetor, capacidade_maxima);
    
    // 1. Compacta os itens validos para o inicio do vetor
    Item tmp[MAX_ITENS];
    int idx = 0;
    for (int i = 0; i < capacidade_maxima; ++i) {
        if (vetor[i].nome[0] != '\0') tmp[idx++] = vetor[i];
    }
    for (int i = 0; i < qtd_atual; ++i) vetor[i] = tmp[i];
    for (int i = qtd_atual; i < capacidade_maxima; ++i) vetor[i].nome[0] = '\0';

    // 2. Aplica o Selection Sort
    comparacoes_ord = 0;
    for (int i = 0; i < qtd_atual - 1; ++i) {
        int indice_minimo = i;
        for (int j = i + 1; j < qtd_atual; ++j) {
            comparacoes_ord++;
            if (comparar_nomes_ci(vetor[j].nome, vetor[indice_minimo].nome) < 0) indice_minimo = j;
        }
        if (indice_minimo != i) trocar_itens(&vetor[i], &vetor[indice_minimo]);
    }
}

/* Busca binaria iterativa em vetor ORDENADO. Retorna indice ou -1. */
int buscaBinariaIterativa(Item vetor[], int n, const char* nome) {
    int inicio = 0, fim = n - 1;
    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;
        comparacoes_binaria++;
        int cmp = comparar_nomes_ci(vetor[meio].nome, nome);
        
        if (cmp == 0) return meio;
        else if (cmp < 0) inicio = meio + 1;
        else fim = meio - 1;
    }
    return -1;
}

/* Busca binaria recursiva */
int buscaBinariaRecursiva(Item vetor[], int inicio, int fim, const char* nome) {
    if (inicio > fim) return -1;
    
    int meio = inicio + (fim - inicio) / 2;
    comparacoes_binaria++;
    int cmp = comparar_nomes_ci(vetor[meio].nome, nome);
    
    if (cmp == 0) return meio;
    else if (cmp < 0) return buscaBinariaRecursiva(vetor, meio + 1, fim, nome);
    else return buscaBinariaRecursiva(vetor, inicio, meio - 1, nome);
}

/* ---------- Operacoes sobre Lista Encadeada ---------- */

/* Insercao no inicio (mais eficiente para lista simples) */
void inserirNoInicioLista(No** inicio, Item item) {
    No* novo = (No*) malloc(sizeof(No));
    if (!novo) { printf("Erro de alocacao de memoria (malloc).\n"); return; }
    
    novo->dados = item;
    novo->proximo = *inicio;
    *inicio = novo;
}

/* Remove o primeiro no que contem o nome procurado (busca sequencial) */
int removerPorNomeLista(No** inicio, const char* nome) {
    No* atual = *inicio;
    No* anterior = NULL;
    
    while (atual != NULL) {
        comparacoes_sequencial_lista++;
        if (comparar_nomes_ci(atual->dados.nome, nome) == 0) {
            // Remove o no
            if (anterior == NULL) *inicio = atual->proximo; // Primeiro elemento
            else anterior->proximo = atual->proximo; // Elemento no meio/fim
            
            free(atual);
            return 1;
        }
        anterior = atual;
        atual = atual->proximo;
    }
    return 0; // Nao encontrado
}

void listarLista(No* inicio) {
    printf("\n--- Inventario da Lista Encadeada ---\n");
    if (!inicio) { printf("(Lista vazia)\n"); return; }
    
    int indice = 0;
    No* atual = inicio;
    while (atual != NULL) {
        printf("[%d] Nome: %s | Tipo: %s | Qtd: %d\n", indice++, atual->dados.nome, atual->dados.tipo, atual->dados.quantidade);
        atual = atual->proximo;
    }
}

/* Busca sequencial na lista (retorna ponteiro para o no ou NULL) */
No* buscarSequencialLista(No* inicio, const char* nome) {
    No* atual = inicio;
    while (atual != NULL) {
        comparacoes_sequencial_lista++;
        if (comparar_nomes_ci(atual->dados.nome, nome) == 0) return atual;
        atual = atual->proximo;
    }
    return NULL;
}

/* Libera toda a memoria alocada pela lista */
void liberarLista(No** inicio) {
    No* atual = *inicio;
    while (atual) {
        No* prox = atual->proximo;
        free(atual);
        atual = prox;
    }
    *inicio = NULL;
}

/* ---------- Interface de usuario ---------- */

// Ler um item do usuario
Item lerItemDoUsuario() {
    Item it;
    printf("Nome: ");
    ler_texto(it.nome, sizeof(it.nome));
    printf("Tipo (ex: arma, municao, cura): ");
    ler_texto(it.tipo, sizeof(it.tipo));
    
    int q = -1;
    while (q < 0) {
        printf("Quantidade (>=0): ");
        if (scanf("%d", &q) != 1) {
            printf("Entrada invalida. Digite um numero inteiro.\n");
            limpar_buffer();
            q = -1; continue;
        }
        limpar_buffer();
        if (q < 0) printf("Quantidade deve ser >= 0.\n");
    }
    it.quantidade = q;
    return it;
}

void menuPrincipal() {
    printf("\n=== Inventario Free Fire - ED ===\n");
    printf("1 - Manipular VETOR (estrutura estatica)\n");
    printf("2 - Manipular LISTA (estrutura dinamica encadeada)\n");
    printf("0 - Sair do programa\n");
    printf("Escolha: ");
}

void menuVetor() {
    printf("\n--- Operacoes no VETOR ---\n");
    printf("1 - Inserir item\n");
    printf("2 - Remover item por nome\n");
    printf("3 - Listar itens\n");
    printf("4 - Buscar SEQUENCIAL\n");
    printf("5 - Ordenar (Selection Sort)\n");
    printf("6 - Buscar BINARIA (Iterativa)\n");
    printf("7 - Buscar BINARIA (Recursiva)\n");
    printf("8 - Exibir contadores de comparacoes\n");
    printf("0 - Voltar\n");
    printf("Escolha: ");
}

void menuLista() {
    printf("\n--- Operacoes na LISTA ---\n");
    printf("1 - Inserir item (no inicio)\n");
    printf("2 - Remover item por nome\n");
    printf("3 - Listar itens\n");
    printf("4 - Buscar SEQUENCIAL\n");
    printf("5 - Exibir contadores de comparacoes\n");
    printf("0 - Voltar\n");
    printf("Escolha: ");
}

// Exibe os contadores
void exibirContadores() {
    printf("\n--- Estatisticas de Comparacoes ---\n");
    printf("Busca Sequencial (vetor): %ld\n", comparacoes_sequencial_vetor);
    printf("Busca Sequencial (lista): %ld\n", comparacoes_sequencial_lista);
    printf("Busca Binaria (total): %ld\n", comparacoes_binaria);
    printf("Ordenacao (Selection Sort): %ld\n", comparacoes_ord);
}

/* ---------- MAIN ---------- */
int main() {
    Item vetor[MAX_ITENS];
    inicializarVetor(vetor, MAX_ITENS);
    No* lista = NULL; // Ponteiro para o inicio da lista

    int opcao_main = -1;
    while (1) {
        menuPrincipal();
        if (scanf("%d", &opcao_main) != 1) {
            printf("Entrada invalida. Tente novamente.\n");
            limpar_buffer();
            continue;
        }
        limpar_buffer();

        if (opcao_main == 0) break;

        if (opcao_main == 1) {
            // Menu vetor
            int opc;
            do {
                menuVetor();
                if (scanf("%d", &opc) != 1) { printf("Entrada invalida.\n"); limpar_buffer(); continue; }
                limpar_buffer();

                if (opc == 1) {
                    if (tamanhoVetor(vetor, MAX_ITENS) >= MAX_ITENS) {
                        printf("Vetor cheio (capacidade %d).\n", MAX_ITENS);
                    } else {
                        Item it = lerItemDoUsuario();
                        if (inserirItemVetor(vetor, MAX_ITENS, it)) printf("Item '%s' inserido.\n", it.nome);
                        else printf("Falha ao inserir item.\n");
                    }
                } else if (opc == 2) {
                    char nome[MAX_NOME];
                    printf("Nome do item a remover: ");
                    ler_texto(nome, sizeof(nome));
                    if (removerItemVetor(vetor, MAX_ITENS, nome)) printf("Item '%s' removido.\n", nome);
                    else printf("Item nao encontrado.\n");
                } else if (opc == 3) {
                    listarVetor(vetor, MAX_ITENS);
                } else if (opc == 4) {
                    char nome[MAX_NOME];
                    printf("Nome a buscar (sequencial): ");
                    ler_texto(nome, sizeof(nome));
                    int idx = buscarSequencialVetor(vetor, MAX_ITENS, nome);
                    if (idx >= 0) printf("Encontrado no indice %d: %s (comparacoes: %ld)\n", idx, vetor[idx].nome, comparacoes_sequencial_vetor);
                    else printf("Nao encontrado (comparacoes: %ld)\n", comparacoes_sequencial_vetor);
                } else if (opc == 5) {
                    selectionSortVetor(vetor, MAX_ITENS);
                    printf("Vetor ordenado por nome (Selection Sort). Total de comparacoes: %ld\n", comparacoes_ord);
                } else if (opc == 6 || opc == 7) {
                    int qtd_atual = tamanhoVetor(vetor, MAX_ITENS);
                    if (qtd_atual == 0) { printf("Vetor vazio.\n"); continue; }
                    
                    char nome[MAX_NOME];
                    printf("Nome a buscar (binaria): ");
                    ler_texto(nome, sizeof(nome));
                    
                    comparacoes_binaria = 0; // Reseta o contador para a busca binaria
                    int idx = -1;
                    
                    if (opc == 6) idx = buscaBinariaIterativa(vetor, qtd_atual, nome);
                    else idx = buscaBinariaRecursiva(vetor, 0, qtd_atual - 1, nome);
                    
                    if (idx >= 0) printf("Encontrado no indice %d: %s (comparacoes: %ld)\n", idx, vetor[idx].nome, comparacoes_binaria);
                    else printf("Nao encontrado (comparacoes: %ld)\n", comparacoes_binaria);
                    
                } else if (opc == 8) {
                    exibirContadores();
                } else if (opc == 0) {
                    /* voltar ao menu principal */
                } else {
                    printf("Opcao invalida.\n");
                }

            } while (opc != 0);

        } else if (opcao_main == 2) {
            // Menu lista encadeada
            int opc;
            do {
                menuLista();
                if (scanf("%d", &opc) != 1) { printf("Entrada invalida.\n"); limpar_buffer(); continue; }
                limpar_buffer();

                if (opc == 1) {
                    Item it = lerItemDoUsuario();
                    inserirNoInicioLista(&lista, it);
                    printf("Item '%s' inserido no inicio da lista.\n", it.nome);
                } else if (opc == 2) {
                    char nome[MAX_NOME];
                    printf("Nome do item a remover: ");
                    ler_texto(nome, sizeof(nome));
                    if (removerPorNomeLista(&lista, nome)) printf("Item '%s' removido.\n", nome);
                    else printf("Item nao encontrado.\n");
                } else if (opc == 3) {
                    listarLista(lista);
                } else if (opc == 4) {
                    char nome[MAX_NOME];
                    printf("Nome a buscar (sequencial): ");
                    ler_texto(nome, sizeof(nome));
                    No* res = buscarSequencialLista(lista, nome);
                    if (res) printf("Encontrado: %s | Tipo: %s | Qtd: %d (comparacoes: %ld)\n", res->dados.nome, res->dados.tipo, res->dados.quantidade, comparacoes_sequencial_lista);
                    else printf("Nao encontrado (comparacoes: %ld)\n", comparacoes_sequencial_lista);
                } else if (opc == 5) {
                    exibirContadores();
                } else if (opc == 0) {
                    /* voltar */
                } else {
                    printf("Opcao invalida.\n");
                }
            } while (opc != 0);
        } else {
            printf("Opcao invalida no menu principal.\n");
        }
    }

    liberarLista(&lista);
    printf("Programa finalizado.\n");
    return 0;
}