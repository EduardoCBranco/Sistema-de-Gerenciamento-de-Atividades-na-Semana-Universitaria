#include "abb.h"
#include "atividade.h"
#include "historico.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ehEspaco(char c){
    return (c == ' ' || c == '\n' || c == '\t' || c == '\r');
}

int verificar(const char *string, int *valor){
    if(string == NULL || string[0] == '\0'){
        return 0;
    }

    int resultadoVerificado = 0;
    int i;
    for(i = 0; string[i] != '\0'; i++){
        if(string[i] < '0' || string[i] > '9'){
            return 0;
        }
        resultadoVerificado = resultadoVerificado*10 + (string[i] - '0');
    }

    if(resultadoVerificado <= 0){
        return 0;
    }

    *valor = resultadoVerificado;
    return 1;
}

int criarTokens(char *linha, char *tokens[], int qtdMaxTokens){
    int contador = 0;
    char *p = linha;
    while(*p != '\0'){
        while(*p != '\0' && ehEspaco(*p)){
            p++;
        }
        if(*p == '\0'){
            break;
        }
        if(contador < qtdMaxTokens){
            tokens[contador] = p;
        }
        contador++;
        while(*p != '\0' && !ehEspaco(*p)){
            p++;
        }
        if(*p != '\0'){
            *p = '\0';
            p++;
        }
    }
    return contador;
}

int main(void){
    NoABB *raiz = NULL;
    Historico *historico = inicializarHistorico();
    if(historico == NULL){
        return 1;
    }
    char linha[200];
    char *tokens[6];

    while(fgets(linha, sizeof(linha), stdin) != NULL){
        int qtdTokens = criarTokens(linha, tokens, 6);
        if(qtdTokens == 0 || tokens[0][0] == '#'){
            continue;
        }

        char *comando = tokens[0];

        if(strcmp(comando, "CRIAR") == 0){
            int codigo;
            int capacidade;
            if(qtdTokens != 4 || tokens[3][0] == '\0' || !verificar(tokens[1], &codigo) || !verificar(tokens[2], &capacidade)){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            if(buscarElementoABB(raiz, codigo) != NULL){
                printf("ERRO ATIVIDADE_EXISTE\n");
                continue;
            }
            Atividade *novo = criarAtividade(codigo, capacidade, tokens[3]);
            if(novo != NULL){
                raiz = inserirElementoABB(raiz, novo);
                inserirFimHistorico(historico, "CADASTRO", codigo, 0);
                printf("OK CRIAR %d\n", codigo);
            }
        }else if(strcmp(comando, "INSCREVER") == 0){
            int codigo;
            int matricula;
            if(qtdTokens != 4 || tokens[3][0] == '\0' || !verificar(tokens[1], &codigo) || !verificar(tokens[2], &matricula)){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoABB *no = buscarElementoABB(raiz, codigo);
            if(no == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n");
                continue;
            }
            inscreverNaAtividade(no->atividade, matricula, tokens[3], historico);
        }else if(strcmp(comando, "CANCELAR") == 0){
            int codigo;
            int matricula;
            if(qtdTokens != 3 || !verificar(tokens[1], &codigo) || !verificar(tokens[2], &matricula)){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoABB *no = buscarElementoABB(raiz, codigo);
            if(no == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n");
                continue;
            }
            cancelarNaAtividade(no->atividade, matricula, historico);
        }else if(strcmp(comando, "AUMENTAR") == 0){
            int codigo;
            int incremento;
            if(qtdTokens != 3 || !verificar(tokens[1], &codigo) || !verificar(tokens[2], &incremento)){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoABB *no = buscarElementoABB(raiz, codigo);
            if(no == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n");
                continue;
            }
            aumentarCapacidadeDaAtividade(no->atividade, incremento, historico);
        }else if(strcmp(comando, "BUSCAR") == 0){
            int codigo;
            if(qtdTokens != 2 || !verificar(tokens[1], &codigo)){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoABB *no = buscarElementoABB(raiz, codigo);
            if(no == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n");
                continue;
            }
            imprimirAtividade(no->atividade);
        }else if(strcmp(comando, "INSCRITOS") == 0){
            int codigo;
            if(qtdTokens != 2 || !verificar(tokens[1], &codigo)){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoABB *no = buscarElementoABB(raiz, codigo);
            if(no == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n");
                continue;
            }
            imprimirInscritos(no->atividade);
        }else if(strcmp(comando, "ESPERA") == 0){
            int codigo;
            if(qtdTokens != 2 || !verificar(tokens[1], &codigo)){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoABB *no = buscarElementoABB(raiz, codigo);
            if(no == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n");
                continue;
            }
            imprimirEsperaAtividade(no->atividade);
        }else if(strcmp(comando, "LISTAR") == 0){
            if(qtdTokens != 1){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            listarABB(raiz);
        }else if(strcmp(comando, "ARVORE") == 0){
            if(qtdTokens != 1){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            imprimirArvoreInformacoes(raiz);
        }else if(strcmp(comando, "HISTORICO") == 0){
            if(qtdTokens != 1){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            imprimirHistorico(historico);
        }else if(strcmp(comando, "RELATORIO") == 0){
            if(qtdTokens != 1){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            imprimirRelatorioABB(raiz);
        }else if(strcmp(comando, "FIM") == 0){
            if(qtdTokens != 1){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            printf("FIM\n");
            break;
        }else{
            printf("ERRO PARAMETROS\n");
        }
    }

    liberarABB(raiz);
    liberarHistorico(historico);
    return 0;
}