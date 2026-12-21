#include "fila.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FilaEspera *inicializarFila(void){
    FilaEspera *fila = (FilaEspera*) malloc(sizeof(FilaEspera));
    if(fila == NULL){
        return NULL;
    }
    fila->inicio = NULL;
    fila->fim = NULL;
    return fila;
}

int liberarFila(FilaEspera *fila){
    if(fila == NULL){
        return 0;
    }
    NoFila *aux = fila->inicio;
    while(aux != NULL){
        NoFila *temp = aux->prox;
        free(aux);
        aux = temp;
    }
    free(fila);
    return 1;
}

int enqueue(FilaEspera *fila, int matricula, const char *nome){
    if(fila == NULL || nome == NULL){
        return 0;
    }

    NoFila *novo = (NoFila*) malloc(sizeof(NoFila));
    if(novo == NULL){
        return 0;
    }
    novo->matricula = matricula;
    strncpy(novo->nome, nome, sizeof(novo->nome)-1);
    novo->nome[sizeof(novo->nome)-1] = '\0';
    novo->prox = NULL;
    if(fila->inicio == NULL){
        fila->inicio = novo;
        fila->fim = novo;
        return 1;
    }
    fila->fim->prox = novo;
    fila->fim = novo;
    return 1;
}

int dequeue(FilaEspera *fila, int *matriculaRemovida, char *nomeRemovido, int tamNome){
    if(fila == NULL || fila->inicio == NULL){
        return 0;
    }

    NoFila *removido = fila->inicio;
    if(matriculaRemovida != NULL){
        *matriculaRemovida = removido->matricula;
    }
    if(nomeRemovido != NULL && tamNome > 0){
        strncpy(nomeRemovido, removido->nome, (size_t)tamNome-1);
        nomeRemovido[tamNome-1] ='\0';
    }

    fila->inicio = removido->prox;
    if(fila->inicio == NULL){
        fila->fim = NULL;
    }
    free(removido);
    return 1;
}

int removerMatriculaFila(FilaEspera *fila, int matricula){
    if(fila == NULL || fila->inicio == NULL){
        return 0;
    }

    NoFila *alvo = buscarElementoFila(fila, matricula);
    if(alvo == NULL){
        return 0;
    }
    if(alvo == fila->inicio){
        fila->inicio = alvo->prox;
        if(fila->inicio == NULL){
            fila->fim = NULL;
        }
        free(alvo);
        return 1;
    }

    NoFila *aux = fila->inicio;
    while(aux->prox != alvo){
        aux = aux->prox;
    }
    aux->prox = alvo->prox;
    if(aux->prox == NULL){
        fila->fim = aux;
    }
    free(alvo);
    return 1;
}

NoFila *buscarElementoFila(const FilaEspera *fila, int matricula){
    if(fila == NULL){
        return NULL;
    }

    NoFila *aux = fila->inicio;
    while(aux != NULL){
        if(aux->matricula == matricula){
            return aux;
        }
        aux = aux->prox;
    }
    return NULL;
}

int frontFila(const FilaEspera *fila, int *matricula, char *nome){
    if(fila == NULL || fila->inicio == NULL){
        return 0;
    }
    if(matricula != NULL){
        *matricula = fila->inicio->matricula;
    }
    if(nome != NULL){
        strncpy(nome, fila->inicio->nome, sizeof(fila->inicio->nome)-1);
        nome[sizeof(fila->inicio->nome)-1] = '\0';
    }
    return 1;
}

int imprimirFila(const FilaEspera *fila){
    if(fila == NULL){
        return 0;
    }

    NoFila *aux = fila->inicio;
    while(aux != NULL){
        printf(" %d", aux->matricula);
        aux = aux->prox;
    }
    return 1;
}
