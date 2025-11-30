#ifndef ITEM_H
#define ITEM_H

#define MAX_NOME 30
#define MAX_TIPO 20
#define MAX_ITENS_NOVATO 10
#define MAX_COMPONENTES_MESTRE 20

typedef struct {
    char nome[MAX_NOME];
    char tipo[MAX_TIPO];
    int quantidade;
    int prioridade; /* 1..10 */
} Item;

#endif /* ITEM_H */
