# Codigo da Ilha - Edicao Free Fire

Projeto em C com tres niveis (Novato, Aventureiro, Mestre) para gerenciar uma mochila / componentes.

## Estrutura do projeto

```
include/
  item.h
  sort.h
src/
  main.c
  novato.c
  aventureiro.c
  mestre.c
  sort.c
Makefile
.gitignore
README.md
```

## Como compilar

Recomendado: MSYS2 UCRT64 ou Linux.

```sh
make
./codigodailha    # no MSYS2 use ./codigodailha, no PowerShell use .\codigodailha.exe
```

Ou sem make:

```sh
gcc -Iinclude src/*.c -o codigodailha
```

## Funcionalidades

- Nivel Novato: inventario estatico (ate 10 itens) - adicionar, remover, listar.
- Nivel Aventureiro: mochila dinamica com busca sequencial.
- Nivel Mestre: cadastro de ate 20 componentes, ordenacao (bubble/insertion/selection),
  busca binaria por nome (aplicavel apos ordenar por nome), contagem de comparacoes e medicao de tempo.

## Observacoes

- Todas as entradas utilizam fgets para seguranca.
- Strings em ASCII para compatibilidade.
