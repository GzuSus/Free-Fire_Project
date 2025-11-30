#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "item.h"

/* Novato: vetor estatico de ate 10 itens.
   Funcoes: adicionar, remover por nome, listar.
*/

static Item mochila[MAX_ITENS_NOVATO];
static int numItens = 0;

static void limpar_nova_linha(char *s) {
    s[strcspn(s,"\n")] = '\0';
}

void novato_menu() {
    char buffer[64];
    while (1) {
        printf("\n--- NOVATO: Inventario Basico ---\n");
        printf("1 - Adicionar item\n2 - Remover item por nome\n3 - Listar itens\n0 - Voltar\nEscolha: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        int opc = atoi(buffer);
        if (opc == 0) break;
        if (opc == 1) {
            if (numItens >= MAX_ITENS_NOVATO) {
                printf("Mochila cheia (max %d itens).\n", MAX_ITENS_NOVATO);
                continue;
            }
            Item it;
            printf("Nome: ");
            fgets(it.nome, sizeof(it.nome), stdin); limpar_nova_linha(it.nome);
            printf("Tipo: ");
            fgets(it.tipo, sizeof(it.tipo), stdin); limpar_nova_linha(it.tipo);
            printf("Quantidade: ");
            fgets(buffer, sizeof(buffer), stdin);
            it.quantidade = atoi(buffer);
            it.prioridade = 0;
            mochila[numItens++] = it;
            printf("Item adicionado.\n");
        } else if (opc == 2) {
            if (numItens == 0) { printf("Nada a remover.\n"); continue; }
            char nome[MAX_NOME];
            printf("Nome do item a remover: ");
            fgets(nome, sizeof(nome), stdin); limpar_nova_linha(nome);
            int found = -1;
            for (int i=0;i<numItens;i++){
                if (strcmp(mochila[i].nome, nome)==0) { found = i; break; }
            }
            if (found==-1) { printf("Item nao encontrado.\n"); continue; }
            for (int j=found;j<numItens-1;j++) mochila[j]=mochila[j+1];
            numItens--;
            printf("Item removido.\n");
        } else if (opc == 3) {
            if (numItens==0) { printf("Mochila vazia.\n"); continue; }
            printf("\nLista de itens:\n");
            printf("%-3s %-30s %-15s %-10s\n","N","NOME","TIPO","QUANT.");
            for (int i=0;i<numItens;i++){
                printf("%-3d %-30s %-15s %-10d\n", i+1, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
            }
        } else {
            printf("Opcao invalida.\n");
        }
    }
}
