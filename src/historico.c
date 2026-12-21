#include "historico.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Historico *inicializarHistorico(void){
    Historico *historico = (Historico*) malloc(sizeof(Historico));
    if(historico == NULL){
        return NULL;
    }
    historico->total = 0;
    historico->proximoSeq = 1;
    historico->inicio = NULL;
    historico->fim = NULL;
    return historico;
}

int liberarHistorico(Historico *historico){
    if(historico == NULL){
        return 0;
    }
    NoHistorico *aux = historico->inicio;
    while(aux != NULL){
        NoHistorico *temp = aux->prox;
        free(aux);
        aux = temp;
    }
    free(historico);
    return 1;
}

int inserirFimHistorico(Historico *historico, const char *tipo, int codigoAtividade, int matricula){
    if(historico == NULL || tipo == NULL){
        return 0;
    }

    NoHistorico *novo = (NoHistorico*) malloc(sizeof(NoHistorico));
    if(novo == NULL){
        return 0;
    }

    novo->sequencia = historico->proximoSeq;
    strncpy(novo->tipo, tipo, sizeof(novo->tipo)-1);
    novo->tipo[sizeof(novo->tipo)-1] = '\0';
    novo->codigoAtividade = codigoAtividade;
    novo->matricula = matricula;
    novo->prox = NULL;

    historico->proximoSeq++;
    historico->total++;
    if(historico->inicio == NULL){
        historico->inicio = novo;
        historico->fim =novo;
        return 1;
    }
    historico->fim->prox = novo;
    historico->fim = novo;
    return 1;
}

int imprimirHistorico(const Historico *historico){
    if(historico == NULL){
        return 0;
    }

    printf("HISTORICO %d\n", historico->total);

    NoHistorico *aux = historico->inicio;
    while(aux != NULL){
        printf("EVENTO %d %s %d %d\n", aux->sequencia, aux->tipo, aux->codigoAtividade, aux->matricula);
        aux = aux->prox;
    }

    return 1;
}