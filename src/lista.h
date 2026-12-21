#ifndef LISTA_H
#define LISTA_H

typedef struct NoLista{
    int matricula;
    char nome[100];
    struct NoLista *prox;
}NoLista;

typedef struct ListaInscritos{
    NoLista *inicio;
    NoLista *fim;
}ListaInscritos;

ListaInscritos *inicializarLista(void);
int finalizarLista(ListaInscritos *lista);
int inserirFimLista(ListaInscritos *lista, int matricula, const char *nome);
int removerMatriculaLista(ListaInscritos *lista, int matricula);
NoLista *buscarElementoLista(const ListaInscritos *lista, int matricula);
int imprimirLista(const ListaInscritos *lista);

#endif