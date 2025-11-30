#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "item.h"

/* forward declarations of menus in other modules */
void novato_menu(void);
void aventureiro_menu(void);
void mestre_menu(void);

static void limpar_nova_linha(char *s) { s[strcspn(s,"\n")] = '\0'; }

int main(void) {
    srand((unsigned int) time(NULL));
    char buf[32];
    while (1) {
        printf("\n=== Codigo da Ilha - Edicao Free Fire ===\n");
        printf("Escolha o nivel:\n1 - Novato\n2 - Aventureiro\n3 - Mestre\n0 - Sair\nEscolha: ");
        if (!fgets(buf, sizeof(buf), stdin)) break;
        int opt = atoi(buf);
        if (opt == 0) { printf("Saindo...\n"); break; }
        if (opt == 1) novato_menu();
        else if (opt == 2) aventureiro_menu();
        else if (opt == 3) mestre_menu();
        else printf("Opcao invalida.\n");
    }
    return 0;
}
