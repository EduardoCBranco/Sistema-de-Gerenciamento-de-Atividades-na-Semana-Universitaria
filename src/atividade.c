#include "atividade.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Atividade *criarAtividade(int codigo, int capacidade, const char *titulo){
    if(titulo == NULL || capacidade <= 0){
        return NULL;
    }

    Atividade *novo = (Atividade*) malloc(sizeof(Atividade));
    if(novo == NULL){
        return NULL;
    }

    novo->listaInscritos = inicializarLista();
    if(novo->listaInscritos == NULL){
        free(novo);
        return NULL;
    }

    novo->filaEspera = inicializarFila();
    if(novo->filaEspera == NULL){
        finalizarLista(novo->listaInscritos);
        free(novo);
        return NULL;
    }

    novo->codigo = codigo;
    strncpy(novo->titulo, titulo, sizeof(novo->titulo)-1);
    novo->titulo[sizeof(novo->titulo)-1] = '\0';
    novo->capacidade = capacidade;
    novo->qtdInscritos = 0;
    novo->qtdEspera = 0;

    return novo;
}

int liberarAtividade(Atividade *atividade){
    if(atividade == NULL){
        return 0;
    }
    finalizarLista(atividade->listaInscritos);
    liberarFila(atividade->filaEspera);
    free(atividade);
    return 1;
}

int inscreverNaAtividade(Atividade *atividade, int matricula, const char *nome, Historico *historico){
    if(atividade == NULL || nome == NULL){
        return 0;
    }

    if(buscarElementoLista(atividade->listaInscritos, matricula) != NULL || buscarElementoFila(atividade->filaEspera, matricula) != NULL){
        printf("ERRO ALUNO_DUPLICADO\n");
        return 0;
    }

    if(atividade->qtdInscritos < atividade->capacidade){
        int inseriuLista = inserirFimLista(atividade->listaInscritos, matricula, nome);
        if(inseriuLista == 0){
            return 0;
        }
        atividade->qtdInscritos++;
        inserirFimHistorico(historico, "INSCRICAO", atividade->codigo, matricula);
        printf("OK INSCRITO %d %d\n", atividade->codigo, matricula);
    }else{
        int inseriuFila = enqueue(atividade->filaEspera, matricula, nome);
        if(inseriuFila == 0){
            return 0;
        }
        atividade->qtdEspera++;
        inserirFimHistorico(historico, "ENTRADA_ESPERA", atividade->codigo, matricula);
        printf("OK ESPERA %d %d %d\n", atividade->codigo, matricula, atividade->qtdEspera);
    }
    return 1;
}

int cancelarNaAtividade(Atividade *atividade, int matricula, Historico *historico){
    if(atividade == NULL){
        return 0;
    }

    NoLista *presenteLista = buscarElementoLista(atividade->listaInscritos, matricula);
    if(presenteLista != NULL){
        removerMatriculaLista(atividade->listaInscritos, matricula);
        atividade->qtdInscritos--;
        inserirFimHistorico(historico, "CANCEL_INSCRICAO", atividade->codigo, matricula);
        printf("OK CANCELADO_INSCRITO %d %d\n", atividade->codigo, matricula);
        if(atividade->qtdEspera > 0){
            int matriculaPromovida;
            char nomePromovido[100];
            if(dequeue(atividade->filaEspera, &matriculaPromovida, nomePromovido, (int) sizeof(nomePromovido))){
                atividade->qtdEspera--;
                inserirFimLista(atividade->listaInscritos, matriculaPromovida, nomePromovido);
                atividade->qtdInscritos++;
                inserirFimHistorico(historico, "PROMOCAO", atividade->codigo, matriculaPromovida);
                printf("PROMOVIDO %d %d\n", atividade->codigo, matriculaPromovida);
            }

        }
        return 1;
    }

    NoFila *presenteFila = buscarElementoFila(atividade->filaEspera, matricula);
    if(presenteFila != NULL){
        removerMatriculaFila(atividade->filaEspera, matricula);
        atividade->qtdEspera--;
        inserirFimHistorico(historico, "CANCEL_ESPERA", atividade->codigo, matricula);
        printf("OK CANCELADO_ESPERA %d %d\n", atividade->codigo, matricula);
        return 1;
    }

    printf("ERRO ALUNO_NAO_ENCONTRADO\n");
    return 0;
}

int aumentarCapacidadeDaAtividade(Atividade *atividade, int incremento, Historico *historico){
    if(atividade == NULL){
        return 0;
    }

    if(incremento <= 0){
        printf("ERRO PARAMETROS\n");
        return 0;
    }

    atividade->capacidade = atividade->capacidade + incremento;
    inserirFimHistorico(historico, "AUMENTO_CAPACIDADE", atividade->codigo, 0);

    int k = (incremento >= atividade->qtdEspera) ? atividade->qtdEspera : incremento;
    printf("OK AUMENTAR %d %d %d\n", atividade->codigo, atividade->capacidade, k);

    int i;
    for(i = 0; i < k; i++){
        int matriculaPromovida;
        char nomePromovido[100];
        if(dequeue(atividade->filaEspera, &matriculaPromovida, nomePromovido, (int) sizeof(nomePromovido))){
            atividade->qtdEspera--;
            inserirFimLista(atividade->listaInscritos, matriculaPromovida, nomePromovido);
            atividade->qtdInscritos++;
            inserirFimHistorico(historico, "PROMOCAO", atividade->codigo,matriculaPromovida);
            printf("PROMOVIDO %d %d\n", atividade->codigo, matriculaPromovida);
        }
    }
    return 1;
}

void imprimirInscritos(const Atividade *atividade){
    if(atividade == NULL){
        return;
    }
    printf("INSCRITOS %d %d", atividade->codigo, atividade->qtdInscritos);
    imprimirLista(atividade->listaInscritos);
    printf("\n");
    return;
}

void imprimirEsperaAtividade(const Atividade *atividade){
    if(atividade == NULL){
        return;
    }
    printf("ESPERA %d %d", atividade->codigo, atividade->qtdEspera);
    imprimirFila(atividade->filaEspera);
    printf("\n");
    return;
}

void imprimirAtividade(const Atividade *atividade){
    if(atividade == NULL){
        return;
    }
    printf("ATIVIDADE %d %s %d %d %d\n", atividade->codigo, atividade->titulo, atividade->capacidade, atividade->qtdInscritos, atividade->qtdEspera);
    return;
}