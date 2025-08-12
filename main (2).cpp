#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura para um contato
struct Contato {
    char nome[50];
    char celular[15];
    struct Contato* esquerda;
    struct Contato* direita;
};

// Função para comparar nomes
int compararNomes(const char* nome1, const char* nome2) {
    return strcmp(nome1, nome2);
}

// Criar um novo contato
struct Contato* criarContato(const char* nome, const char* celular) {
    struct Contato* novo = (struct Contato*)malloc(sizeof(struct Contato));
    if (!novo) {
        printf("Erro ao alocar memória!\n");
        exit(1);
    }
    strcpy(novo->nome, nome);
    strcpy(novo->celular, celular);
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

// Inserir um novo contato na árvore
struct Contato* inserir(struct Contato* raiz, struct Contato* novo) {
    if (raiz == NULL) {
        return novo;
    }
    if (compararNomes(novo->nome, raiz->nome) < 0) {
        raiz->esquerda = inserir(raiz->esquerda, novo);
    } else {
        raiz->direita = inserir(raiz->direita, novo);
    }
    return raiz;
}

// Buscar um contato na árvore
struct Contato* buscar(struct Contato* raiz, const char* nome) {
    if (raiz == NULL || compararNomes(raiz->nome, nome) == 0) {
        return raiz;
    }
    if (compararNomes(nome, raiz->nome) < 0) {
        return buscar(raiz->esquerda, nome);
    } else {
        return buscar(raiz->direita, nome);
    }
}

// Encontrar o menor nó da subárvore
struct Contato* encontrarMinimo(struct Contato* raiz) {
    while (raiz->esquerda != NULL) {
        raiz = raiz->esquerda;
    }
    return raiz;
}

// Remover um contato da árvore
struct Contato* remover(struct Contato* raiz, const char* nome) {
    if (raiz == NULL) {
        return NULL;
    }
    if (compararNomes(nome, raiz->nome) < 0) {
        raiz->esquerda = remover(raiz->esquerda, nome);
    } else if (compararNomes(nome, raiz->nome) > 0) {
        raiz->direita = remover(raiz->direita, nome);
    } else {
        // Caso 1: Nó sem filhos
        if (raiz->esquerda == NULL && raiz->direita == NULL) {
            free(raiz);
            return NULL;
        }
        // Caso 2: Nó com um filho
        if (raiz->esquerda == NULL) {
            struct Contato* temp = raiz->direita;
            free(raiz);
            return temp;
        } else if (raiz->direita == NULL) {
            struct Contato* temp = raiz->esquerda;
            free(raiz);
            return temp;
        }
        // Caso 3: Nó com dois filhos
        struct Contato* temp = encontrarMinimo(raiz->direita);
        strcpy(raiz->nome, temp->nome);
        strcpy(raiz->celular, temp->celular);
        raiz->direita = remover(raiz->direita, temp->nome);
    }
    return raiz;
}

// Listar os contatos em ordem alfabética
void listar(struct Contato* raiz) {
    if (raiz != NULL) {
        listar(raiz->esquerda);
        printf("Nome: %s, Celular: %s\n", raiz->nome, raiz->celular);
        listar(raiz->direita);
    }
}

// Função para entrada segura de dados
void entradaSegura(char* buffer, int tamanho) {
    fgets(buffer, tamanho, stdin);
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0'; // Remover o caractere de nova linha
    }
}

// Menu interativo
void menu() {
    printf("\nMenu:\n");
    printf("1. Adicionar contato\n");
    printf("2. Buscar contato\n");
    printf("3. Remover contato\n");
    printf("4. Listar contatos\n");
    printf("5. Sair\n");
    printf("Escolha uma opção: ");
}

int main() {
    struct Contato* raiz = NULL;
    int opcao;

    do {
        menu();
        scanf("%d", &opcao);
        getchar(); // Consumir o '\n' deixado pelo scanf

        switch (opcao) {
            case 1: {
                // Adicionar contato
                char nome[50], celular[15];
                printf("Nome: ");
                entradaSegura(nome, sizeof(nome));
                printf("Celular: ");
                entradaSegura(celular, sizeof(celular));
                struct Contato* novo = criarContato(nome, celular);
                raiz = inserir(raiz, novo);
                printf("Contato adicionado com sucesso!\n");
                break;
            }
            case 2: {
                // Buscar contato
                char nome[50];
                printf("Nome para buscar: ");
                entradaSegura(nome, sizeof(nome));
                struct Contato* encontrado = buscar(raiz, nome);

                if (encontrado) {
                    printf("Contato encontrado: Nome: %s, Celular: %s\n", encontrado->nome, encontrado->celular);
                } else {
                    printf("Contato não encontrado.\n");
                }
                break;
            }
            case 3: {
                // Remover contato
                char nome[50];
                printf("Nome para remover: ");
                entradaSegura(nome, sizeof(nome));
                raiz = remover(raiz, nome);
                printf("Contato removido (se existente).\n");
                break;
            }
            case 4: {
                // Listar contatos
                if (raiz == NULL) {
                    printf("Nenhum contato cadastrado.\n");
                } else {
                    printf("Contatos:\n");
                    listar(raiz);
                }
                break;
            }
            case 5:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida! Tente novamente.\n");
        }
    } while (opcao != 5);

    return 0;
}
