#include "lista.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ListaInscritos *inicializarLista(void){
    ListaInscritos *lista = (ListaInscritos*) malloc(sizeof(ListaInscritos));
    if(lista == NULL){
        return NULL;
    }
    lista->inicio = NULL;
    lista->fim = NULL;
    return lista;
}

int finalizarLista(ListaInscritos *lista){
    if(lista == NULL){
        return 0;
    }
    NoLista *atual = lista->inicio;
    while(atual != NULL){
        NoLista *temp = atual->prox;
        free(atual);
        atual = temp;
    }
    free(lista);
    return 1;
}

int inserirFimLista(ListaInscritos *lista, int matricula, const char *nome){
    if(lista == NULL || nome == NULL){
        return 0;
    }
    NoLista *novo = (NoLista*) malloc(sizeof(NoLista));
    if(novo == NULL){
        return 0;
    }
    novo->matricula = matricula;
    strncpy(novo->nome, nome, sizeof(novo->nome) - 1);
    novo->nome[sizeof(novo->nome)-1] = '\0';
    novo->prox = NULL;

    if(lista->inicio == NULL){
        lista->inicio = novo;
        lista->fim = novo;
        return 1;
    }

    lista->fim->prox = novo;
    lista->fim = novo;
    return 1;
}

int removerMatriculaLista(ListaInscritos *lista, int matricula){
    if(lista == NULL || lista->inicio == NULL){
        return 0;
    }

    NoLista *alvo = buscarElementoLista(lista, matricula);
    if(alvo == NULL){
        return 0;
    }

    if(alvo == lista->inicio){
        lista->inicio = alvo->prox;
        if(lista->inicio == NULL){
            lista->fim = NULL;
        }
        free(alvo);
        return 1;
    }

    NoLista *aux = lista->inicio;

    while(aux->prox != alvo){
        aux = aux->prox;
    }

    aux->prox = alvo->prox;
    if(aux->prox == NULL){
        lista->fim = aux;
    }
    free(alvo);
    return 1;
}

NoLista *buscarElementoLista(const ListaInscritos *lista, int matricula){
    if(lista == NULL){
        return NULL;
    }
    NoLista *aux = lista->inicio;
    while(aux != NULL){
        if(aux->matricula == matricula){
            return aux;
        }
        aux = aux->prox;
    }
    return NULL;
}

int imprimirLista(const ListaInscritos *lista){
    if(lista == NULL){
        return 0;
    }
    NoLista *aux = lista->inicio;
    while(aux != NULL){
        printf(" %d", aux->matricula);
        aux = aux->prox;
    }
    return 1;
}