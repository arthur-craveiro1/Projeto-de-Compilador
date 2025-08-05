#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "global.h"
#include <strings.h>

// Criacao de um novo no para a arvore: Com campos vazios
PonteiroNo novoNo(){
    PonteiroNo novoNo = (PonteiroNo)malloc(sizeof(NoArvore));

    novoNo->filho[0] = NULL;
    novoNo->filho[1] = NULL;
    novoNo->filho[2] = NULL;

    novoNo->irmao = NULL;

    for(int i = 0; i< MAXLEXEMA; i++){
        novoNo->lexema[i] = 0;
    }

    novoNo->numLinha = 0;

    novoNo->tipoDeclaracao = NuloDecl;

    novoNo->tipoExpressao = NuloExp;

    return novoNo;
}

// Criacao de um novo no para a arvore: Com campos preenchidos
PonteiroNo criaNo(char lexema[MAXLEXEMA], int numLinha, tipoNo tipoNo, tipoDECL tipoDeclaracao, tipoEXP tipoExpressao){
    PonteiroNo novoNo = (PonteiroNo)malloc(sizeof(NoArvore));

    novoNo->filho[0] = NULL;
    novoNo->filho[1] = NULL;
    novoNo->filho[2] = NULL;

    novoNo->irmao = NULL;

    strcpy(novoNo->lexema, lexema);

    novoNo->numLinha = numLinha;

    novoNo->tipoDeclaracao = tipoDeclaracao;

    novoNo->tipo = tipoNo;

    novoNo->tipoExpressao = tipoExpressao;

    return novoNo;
}

// Adiciona um irmao ao no raiz
PonteiroNo adicionaIrmao(PonteiroNo raiz, PonteiroNo no){
    PonteiroNo aux = raiz;

    if(aux == NULL){
        return NULL;
    }

    while(aux->irmao != NULL){
        aux = aux->irmao;
    }

    aux->irmao = no;

    return raiz;
}

// Adiciona um filho ao no raiz
PonteiroNo adicionaFilho(PonteiroNo raiz, PonteiroNo no){
    PonteiroNo aux = raiz;
    int i;

    if(aux == NULL){
        return NULL;
    }

    for(i = 0; i < 3 && aux->filho[i] != NULL; i++);

    aux->filho[i] = no;

    return raiz;
}

// Desaloca Arvore
void desalocaArvore(PonteiroNo raiz){
    if(raiz == NULL){
        return;
    }

    for(int i = 0; i < 3; i++){
        desalocaArvore(raiz->filho[i]);
    }
    desalocaArvore(raiz->irmao);

    free(raiz);
}

// Imprimi arvore
int flagMA = 0; // Flag para imprimir o primeiro print apenas uma vez
const char* obterNomeTipoDECL(tipoDECL tipo) {
    switch (tipo) {
        case IfK: return "IfK";
        case WhileK: return "WhileK";
        case ReturnINT: return "ReturnINT";
        case ReturnVOID: return "ReturnVOID";
        case NuloDecl: return "NuloDecl";
        case VarDeclK: return "VarDeclK";
        case VetDeclK: return "VetDeclK";
        case FunDeclK: return "FunDeclK";
        case VarParamK: return "VarParamK";
        case VetParamK: return "VetParamK";
        case ParamVoid: return "ParamVoid";
        default: return "DesconhecidoDECL";
    }
}
const char* obterNomeTipo(tipoNo tipo){
    switch(tipo){
        case DECLARACAO: return "DECLARACAO";
        case EXPRESSAO: return "EXPRESSAO";
        case NENHUM: return "NENHUM";
    }
}
const char* obterNomeTipoEXP(tipoEXP tipo) {
    switch (tipo) {
        case OpK: return "OpK";
        case OpRel: return "OpRel";
        case ConstK: return "ConstK";
        case IdK: return "IdK";
        case AtivK: return "AtivK";
        case VetorK: return "VetorK";
        case AssignK: return "AssignK";
        case NuloExp: return "NuloExp";
        default: return "DesconhecidoEXP";
    }
}

void imprimeArvoreRecursiva(PonteiroNo raiz, int nivel, FILE* arquivo, const char* prefixo) {
    if (raiz == NULL) return;

    // Prefixo visual de árvore
    for (int i = 0; i < nivel; i++) {
        fprintf(arquivo, "|  ");
    }
    fprintf(arquivo, "|-- [%s] (DECL: %s, EXP: %s)\n",
            raiz->lexema[0] != '\0' ? raiz->lexema : "NULO",
            obterNomeTipoDECL(raiz->tipoDeclaracao),
            obterNomeTipoEXP(raiz->tipoExpressao));

    // Filhos
    for (int i = 0; i < 3; i++) {
        if (raiz->filho[i] != NULL) {
            imprimeArvoreRecursiva(raiz->filho[i], nivel + 1, arquivo, "Filho");
        }
    }

    // Irmão
    if (raiz->irmao != NULL) {
        imprimeArvoreRecursiva(raiz->irmao, nivel, arquivo, "Irmao");
    }
}

void imprimeArvore(PonteiroNo raiz, int num, FILE* arquivoResultado) {
    if (flagMA == 0) {
        flagMA = 1;
        fprintf(arquivoResultado, "\n========== Árvore de Análise Sintática ==========\n");
    }

    imprimeArvoreRecursiva(raiz, 0, arquivoResultado, "");
}
