#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "item.h"

/* Aventureiro: busca sequencial por nome (reutiliza novato storage via interface) */

/* For simplicity, we'll maintain a dynamic list here separate from novato */
static Item *lista = NULL;
static int tamanho = 0;
static int capacidade = 0;

static void ensure_capacity() {
    if (capacidade==0) {
        capacidade = 10;
        lista = (Item*) malloc(sizeof(Item)*capacidade);
    } else if (tamanho >= capacidade) {
        capacidade *= 2;
        lista = (Item*) realloc(lista, sizeof(Item)*capacidade);
    }
}

static void limpar_nova_linha(char *s) { s[strcspn(s,"\n")] = '\0'; }

void aventureiro_menu() {
    char buffer[128];
    while (1) {
        printf("\n--- AVENTUREIRO: Mochila com Busca ---\n");
        printf("1 - Adicionar item\n2 - Buscar item por nome\n3 - Listar itens\n0 - Voltar\nEscolha: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        int opc = atoi(buffer);
        if (opc==0) break;
        if (opc==1) {
            ensure_capacity();
            Item it;
            printf("Nome: "); fgets(it.nome, sizeof(it.nome), stdin); limpar_nova_linha(it.nome);
            printf("Tipo: "); fgets(it.tipo, sizeof(it.tipo), stdin); limpar_nova_linha(it.tipo);
            printf("Quantidade: "); fgets(buffer, sizeof(buffer), stdin); it.quantidade = atoi(buffer);
            it.prioridade = 0;
            lista[tamanho++] = it;
            printf("Item adicionado.\n");
        } else if (opc==2) {
            if (tamanho==0) { printf("Lista vazia.\n"); continue; }
            char nome[MAX_NOME];
            printf("Nome a buscar: "); fgets(nome, sizeof(nome), stdin); limpar_nova_linha(nome);
            int found=-1;
            for (int i=0;i<tamanho;i++){
                if (strcmp(lista[i].nome, nome)==0) { found=i; break; }
            }
            if (found==-1) { printf("Item nao encontrado.\n"); continue; }
            Item *it = &lista[found];
            printf("Item encontrado:\nNome: %s\nTipo: %s\nQuantidade: %d\n", it->nome, it->tipo, it->quantidade);
        } else if (opc==3) {
            if (tamanho==0) { printf("Lista vazia.\n"); continue; }
            printf("\nItens:\n%-3s %-30s %-15s %-10s\n","N","NOME","TIPO","QUANT.");
            for (int i=0;i<tamanho;i++){
                printf("%-3d %-30s %-15s %-10d\n", i+1, lista[i].nome, lista[i].tipo, lista[i].quantidade);
            }
        } else {
            printf("Opcao invalida.\n");
        }
    }
    if (lista) { free(lista); lista = NULL; tamanho=0; capacidade=0; }
}
