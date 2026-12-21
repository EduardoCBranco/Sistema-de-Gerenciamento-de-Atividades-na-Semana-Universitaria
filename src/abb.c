#include "abb.h"
#include <stdio.h>
#include <stdlib.h>

/*Para evitar o desbalanceamento, uma AVL será implementada.*/

int maior(int a, int b){
    return (a > b) ? a : b;
}

int altura(const NoABB *no){
    if(no == NULL){
        return -1;
    }
    return no->altura;
}

int fatorBalanceamento(const NoABB *no){
    if(no == NULL){
        return 0;
    }
    return altura(no->esq) - altura(no->dir);
}

NoABB *rotacaoDireita(NoABB *y){
    NoABB *x = y->esq;
    NoABB *T2 = x->dir;
    x->dir = y;
    y->esq = T2;

    y->altura = maior(altura(y->esq), altura(y->dir)) + 1;
    x->altura = maior(altura(x->esq), altura(x->dir)) + 1;

    return x;
}

NoABB *rotacaoEsquerda(NoABB *x){
    NoABB *y = x->dir;
    NoABB *T2 = y->esq;
    y->esq = x;
    x->dir = T2;

    x->altura = maior(altura(x->esq), altura(x->dir)) + 1;
    y->altura = maior(altura(y->esq), altura(y->dir)) + 1;
    
    return y;
}

void liberarABB(NoABB *raiz){
    if(raiz != NULL){
        liberarABB(raiz->esq);
        liberarABB(raiz->dir);
        liberarAtividade(raiz->atividade);
        free(raiz);
    }
}

NoABB *criarNoABB(Atividade *atividade){
    if(atividade == NULL){
        return NULL;
    }

    NoABB *novo = (NoABB*) malloc(sizeof(NoABB));
    if(novo == NULL){
        return NULL;
    }

    novo->atividade = atividade;
    novo->altura = 0;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

NoABB *inserirElementoABB(NoABB *raiz, Atividade *atividade){
    if(atividade == NULL){
        return raiz;
    }

    if(raiz == NULL){
        return criarNoABB(atividade);
    }

    if(atividade->codigo < raiz->atividade->codigo){
        raiz->esq = inserirElementoABB(raiz->esq, atividade);
    }else if(atividade->codigo > raiz->atividade->codigo){
        raiz->dir = inserirElementoABB(raiz->dir, atividade);
    }else{
        return raiz;
    }

    raiz->altura = 1 + maior(altura(raiz->esq), altura(raiz->dir));
    int fb = fatorBalanceamento(raiz);

    /*Caso 1: Esquerda-Esquerda | Solução: rotacaoDireita(raiz)*/
    if(fb > 1 && atividade->codigo < raiz->esq->atividade->codigo){
        return rotacaoDireita(raiz);
    }

    /*Caso 2: Direita-Direita | Solução: rotacaoEsquerda(raiz)*/
    if(fb < -1 && atividade->codigo > raiz->dir->atividade->codigo){
        return rotacaoEsquerda(raiz);
    }

    /*Caso 3: Esquerda-Direita | Solução: rotacaoEsquerda(raiz->esq) + rotacaoDireita(raiz)*/
    if(fb > 1 && atividade->codigo > raiz->esq->atividade->codigo){
        raiz->esq = rotacaoEsquerda(raiz->esq);
        return rotacaoDireita(raiz);
    }

    /*Caso 4: Direita-Esquerda | Solução: rotacaoDireita(raiz->dir) + rotacaoEsquerda(raiz)*/
    if(fb < -1 && atividade->codigo < raiz->dir->atividade->codigo){
        raiz->dir = rotacaoDireita(raiz->dir);
        return rotacaoEsquerda(raiz);
    }

    return raiz;
}

NoABB *buscarElementoABB(const NoABB *raiz, int codigo){
    if(raiz == NULL || raiz->atividade->codigo == codigo){
        return (NoABB*) raiz;
    }

    if(codigo < raiz->atividade->codigo){
        return buscarElementoABB(raiz->esq, codigo);
    }

    return buscarElementoABB(raiz->dir, codigo);
}

void emOrdem(const NoABB *raiz){
    if(raiz != NULL){
        emOrdem(raiz->esq);
        imprimirAtividade(raiz->atividade);
        emOrdem(raiz->dir);
    }
}

void listarABB(const NoABB *raiz){
    printf("LISTAR %d\n", contarNosABB(raiz));
    emOrdem(raiz);
}

void percorrerResumo(const NoABB *raiz){
    if(raiz != NULL){
        percorrerResumo(raiz->esq);
        printf("RESUMO %d %d %d %d\n", raiz->atividade->codigo, raiz->atividade->capacidade, raiz->atividade->qtdInscritos, raiz->atividade->qtdEspera);
        percorrerResumo(raiz->dir);
    }
}

void imprimirRelatorioABB(const NoABB *raiz){
    printf("RELATORIO %d\n", contarNosABB(raiz));
    percorrerResumo(raiz);
}

int contarNosABB(const NoABB *raiz){
    if(raiz == NULL){
        return 0;
    }
    return 1 + contarNosABB(raiz->esq) + contarNosABB(raiz->dir);
}

int alturaABB(const NoABB *raiz){
    return altura(raiz);
}

void imprimirArvoreInformacoes(const NoABB *raiz){
    printf("ARVORE %d %d\n", contarNosABB(raiz), alturaABB(raiz));
}

