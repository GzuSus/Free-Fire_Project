#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "item.h"
#include "sort.h"

/* Mestre: up to 20 components, multiple sorting algorithms, binary search, timing and comparisons */

static Item componentes[MAX_COMPONENTES_MESTRE];
static int n_componentes = 0;

/* helper */
static void limpar_nova_linha(char *s) { s[strcspn(s,"\n")] = '\0'; }

void mestre_menu() {
    char buffer[128];
    while (1) {
        printf("\n--- MESTRE: Organizacao e ordenacao ---\n");
        printf("1 - Inserir componente (max %d)\n2 - Ordenar (escolher algoritmo)\n3 - Busca binaria por nome (requer ordenacao por nome)\n4 - Mostrar componentes\n0 - Voltar\nEscolha: ", MAX_COMPONENTES_MESTRE);
        if (!fgets(buffer, sizeof(buffer), stdin)) return;
        int opc = atoi(buffer);
        if (opc==0) break;
        if (opc==1) {
            if (n_componentes >= MAX_COMPONENTES_MESTRE) { printf("Limite atingido.\n"); continue; }
            Item it;
            printf("Nome: "); fgets(it.nome, sizeof(it.nome), stdin); limpar_nova_linha(it.nome);
            printf("Tipo: "); fgets(it.tipo, sizeof(it.tipo), stdin); limpar_nova_linha(it.tipo);
            printf("Quantidade: "); fgets(buffer, sizeof(buffer), stdin); it.quantidade = atoi(buffer);
            printf("Prioridade (1..10): "); fgets(buffer, sizeof(buffer), stdin); it.prioridade = atoi(buffer);
            if (it.prioridade <1) it.prioridade=1; if (it.prioridade>10) it.prioridade=10;
            componentes[n_componentes++] = it;
            printf("Componente inserido.\n");
        } else if (opc==2) {
            if (n_componentes==0) { printf("Nada para ordenar.\n"); continue; }
            printf("Escolha algoritmo:\n1 - Bubble sort (por nome)\n2 - Insertion sort (por tipo)\n3 - Selection sort (por prioridade)\nEscolha: ");
            if (!fgets(buffer, sizeof(buffer), stdin)) continue;
            int alg = atoi(buffer);
            long comparacoes = 0;
            clock_t t0 = clock();
            if (alg==1) {
                bubbleSortNome(componentes, n_componentes, &comparacoes);
                printf("Bubble sort por nome concluido.\n");
            } else if (alg==2) {
                insertionSortTipo(componentes, n_componentes, &comparacoes);
                printf("Insertion sort por tipo concluido.\n");
            } else if (alg==3) {
                selectionSortPrioridade(componentes, n_componentes, &comparacoes);
                printf("Selection sort por prioridade concluido.\n");
            } else { printf("Algoritmo invalido.\n"); continue; }
            clock_t t1 = clock();
            double tempo = (double)(t1 - t0) / CLOCKS_PER_SEC;
            printf("Comparacoes: %ld | Tempo (s): %.6f\n", comparacoes, tempo);
        } else if (opc==3) {
            if (n_componentes==0) { printf("Nada para buscar.\n"); continue; }
            char chave[MAX_NOME];
            printf("Nome para buscar: "); fgets(chave, sizeof(chave), stdin); limpar_nova_linha(chave);
            long comps = 0;
            int idx = buscaBinariaPorNome(componentes, n_componentes, chave, &comps);
            if (idx>=0) {
                Item *it = &componentes[idx];
                printf("Encontrado: %s | %s | Prioridade %d | Quantidade %d (comparacoes: %ld)\n",
                       it->nome, it->tipo, it->prioridade, it->quantidade, comps);
            } else {
                printf("Nao encontrado (comparacoes: %ld).\n", comps);
            }
        } else if (opc==4) {
            mostrarComponentes(componentes, n_componentes);
        } else {
            printf("Opcao invalida.\n");
        }
    }
}
