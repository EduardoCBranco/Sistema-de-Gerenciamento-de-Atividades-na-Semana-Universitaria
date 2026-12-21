#ifndef ABB_H
#define ABB_H

#include "atividade.h"

typedef struct NoABB{
    Atividade *atividade;
    int altura;
    struct NoABB *esq;
    struct NoABB *dir;
}NoABB;

void liberarABB(NoABB *raiz);
NoABB *inserirElementoABB(NoABB *raiz, Atividade *atividade);
NoABB *buscarElementoABB(const NoABB *raiz, int codigo);
void listarABB(const NoABB *raiz);
void imprimirRelatorioABB(const NoABB *raiz);
int contarNosABB(const NoABB *raiz);
int alturaABB(const NoABB *raiz);
void imprimirArvoreInformacoes(const NoABB *raiz);

#endif