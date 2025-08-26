#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTATOS 100
#define MAX_NOME 128
#define MAX_TELEFONE 16
#define ARQUIVO "agenda.csv"

typedef struct {
    int ID;
    char nome[MAX_NOME];
    char telefone[MAX_TELEFONE];
} Contato;

void inserir(Contato agenda[], int *total);
void listar(Contato agenda[], int total);
void buscar(Contato agenda[], int total);
void apagar(Contato agenda[], int *total);
void salvar(Contato agenda[], int total);
void carregar(Contato agenda[], int *total);

int main() {
    Contato agenda[MAX_CONTATOS];
    int total = 0;
    
    carregar(agenda, &total);
    
    int opcao;
    do {
        printf("\n=== AGENDA DE CONTATOS ===\n");
        printf("1. Inserir contato\n");
        printf("2. Listar contatos\n");
        printf("3. Buscar contato\n");
        printf("4. Apagar contato\n");
        printf("5. Salvar agenda\n");
        printf("6. Sair\n");
        printf("Escolha uma opção: ");
        
        scanf("%d", &opcao);
        
        switch (opcao) {
            case 1:
                inserir(agenda, &total);
                break;
            case 2:
                listar(agenda, total);
                break;
            case 3:
                buscar(agenda, total);
                break;
            case 4:
                apagar(agenda, &total);
                break;
            case 5:
                salvar(agenda, total);
                break;
            case 6:
                printf("Saindo.\n");
                break;
            default:
                printf("Opção inválida!\n");
        }
    } while (opcao != 6);
    
    return 0;
}

void carregar(Contato agenda[], int *total) {
    FILE *arquivo = fopen(ARQUIVO, "r");
    if (arquivo == NULL) {
        printf("Nenhum arquivo encontrado.\n");
        return;
    }

    while (fscanf(arquivo, "%d,%127[^,],%15s\n", 
           &agenda[*total].ID, 
           agenda[*total].nome, 
           agenda[*total].telefone) == 3) {
        (*total)++;
    }

    fclose(arquivo);
    printf("Carregados %d contatos .\n", *total);
}

void inserir(Contato agenda[], int *total) {
    if (*total >= MAX_CONTATOS) {
        printf("Agenda cheia!\n");
        return;
    }
    
    printf("Nome: ");
    scanf(" %[^\n]", agenda[*total].nome);
    
    printf("Telefone: ");
    scanf(" %[^\n]", agenda[*total].telefone);
    
    
    if (*total == 0) {
        agenda[*total].ID = 1;
    } else {
        agenda[*total].ID = agenda[*total - 1].ID + 1;
    }
    
    (*total)++;
    printf("Contato adicionado! ID: %d\n", agenda[*total - 1].ID);
}

void listar(Contato agenda[], int total) {
    if (total == 0) {
        printf("Agenda vazia!\n");
        return;
    }
    
    printf("\n=== LISTA DE CONTATOS ===\n");
    printf("ID\tNome\t\tTelefone\n");
    printf("------------------------------\n");
    
    for (int i = 0; i < total; i++) {
        printf("%d\t%s\t%s\n", agenda[i].ID, agenda[i].nome, agenda[i].telefone);
    }
    printf("Total: %d contatos\n", total);
}

void buscar(Contato agenda[], int total) {
    if (total == 0) {
        printf("Agenda vazia!\n");
        return;
    }
    
    char busca[127];
    printf("Digite nome ou telefone para buscar: ");
    scanf(" %[^\n]", busca);
    printf("\n=== RESULTADOS ===\n");
    int encontrados = 0;
    
    for (int i = 0; i < total; i++) {
        if (strstr(agenda[i].nome, busca) != NULL || 
            strstr(agenda[i].telefone, busca) != NULL) {
            printf("%d\t%s\t%s\n", agenda[i].ID, agenda[i].nome, agenda[i].telefone);
            encontrados++;
        }
    }
    
    if (encontrados == 0) {
        printf("Nenhum contato encontrado.\n");
    }
}

void apagar(Contato agenda[], int *total) {
    if (*total == 0) {
        printf("Agenda vazia!\n");
        return;
    }
    
    int id;
    printf("Digite o ID do contato a apagar: ");
    scanf("%d", &id);
    
    for (int i = 0; i < *total; i++) {
        if (agenda[i].ID == id) {
            for (int j = i; j < *total - 1; j++) {
                agenda[j] = agenda[j + 1];
            }
            (*total)--;
            printf("Contato apagado com sucesso!\n");
            return;
        }
    }
    
    printf("Contato com ID %d não encontrado.\n", id);
}

void salvar(Contato agenda[], int total) {
    FILE *file = fopen(ARQUIVO, "w");
    if (file == NULL) {
        printf("Erro ao criar arquivo!\n");
        return;
    }
    
    for (int i = 0; i < total; i++) {
        fprintf(file, "%d,%s,%s\n", agenda[i].ID, agenda[i].nome, agenda[i].telefone);
    }
    
    fclose(file);
    printf("Agenda salva em %s\n", ARQUIVO);
}