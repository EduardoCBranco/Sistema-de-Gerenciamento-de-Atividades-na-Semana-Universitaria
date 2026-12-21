#ifndef FILA_H
#define FILA_H

typedef struct NoFila{
    int matricula;
    char nome[100];
    struct NoFila *prox;
}NoFila;

typedef struct FilaEspera{
    NoFila *inicio;
    NoFila *fim;
}FilaEspera;

FilaEspera *inicializarFila(void);
int liberarFila(FilaEspera *fila);
int enqueue(FilaEspera *fila, int matricula, const char *nome);
int dequeue(FilaEspera *fila, int *matriculaRemovida, char *nomeRemovido, int tamNome);
int removerMatriculaFila(FilaEspera *fila, int matricula);
NoFila *buscarElementoFila(const FilaEspera *fila, int matricula);
int frontFila(const FilaEspera *fila, int *matricula, char *nome);
int imprimirFila(const FilaEspera *fila);

#endif