#ifndef HISTORICO_H
#define HISTORICO_H

typedef struct NoHistorico{
    int sequencia;
    char tipo[50];
    int codigoAtividade;
    int matricula;
    struct NoHistorico *prox;
}NoHistorico;

typedef struct Historico{
    NoHistorico *inicio;
    NoHistorico *fim;
    int total;
    int proximoSeq;
}Historico;

Historico *inicializarHistorico(void);
int liberarHistorico(Historico *historico);
int inserirFimHistorico(Historico *historico, const char *tipo, int codigoAtividade, int matricula);
int imprimirHistorico(const Historico *historico);

#endif