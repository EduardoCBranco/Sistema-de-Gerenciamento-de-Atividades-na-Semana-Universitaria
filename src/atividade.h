#ifndef ATIVIDADE_H
#define ATIVIDADE_H

#include "lista.h"
#include "fila.h"
#include "historico.h"

typedef struct Atividade{
    int codigo;
    char titulo[100];
    int capacidade;
    int qtdInscritos;
    int qtdEspera;
    ListaInscritos *listaInscritos;
    FilaEspera *filaEspera;
}Atividade;

Atividade *criarAtividade(int codigo, int capacidade, const char *titulo);
int liberarAtividade(Atividade *atividade);
int inscreverNaAtividade(Atividade *atividade, int matricula, const char *nome, Historico *historico);
int cancelarNaAtividade(Atividade *atividade, int matricula, Historico *historico);
int aumentarCapacidadeDaAtividade(Atividade *atividade, int incremento, Historico *historico);
void imprimirInscritos(const Atividade *atividade);
void imprimirEsperaAtividade(const Atividade *atividade);
void imprimirAtividade(const Atividade *atividade);

#endif