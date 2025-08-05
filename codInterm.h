#ifndef _CODIGOINTERMEDIARIO_H_
#define _CODIGOINTERMEDIARIO_H_
#include "global.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include "tabelaSimbolos.h"
/* Tiramos o addi e subi mas ai quando for no tradutor a gente pensa num jeito de implementar
 */
typedef enum{
    add, sub, mult, div1, 
    loadVar, loadAd, store, move, halt, nops, seq, sne, sgt, sge, slt, sle,
    jump, jumpReg, JumpLink, IN, OUT, alocaMemVar, alocaMemVet, 
    IfFalse, label_op, funInicio, 
    funFim, loadVet, param, call, stack, pop // tira o parametro
}instrucoes;

typedef enum{
    Vazio, Const, String
}TipoAddress;

typedef struct{
    TipoAddress tipo;
    union{
        int val;
        char *nome;
    }conteudo;
}Endereco;

typedef struct ListaNoQuad{
    instrucoes op;
    Endereco end1, end2, end3;
    struct ListaNoQuad *prox;
}QuadLista;

// inline bool is_temp_register(const char *str);
char* solicitaRegTemp();
char * createLabel();
void inserirNo(instrucoes op, Endereco e1, Endereco e2, Endereco e3);
instrucoes getOp(char * lexema);
static void geraExp(PonteiroNo t, PonteiroItem *tabela);
static void geraCod(PonteiroNo t, PonteiroItem *tabela);
static void geraStmt(PonteiroNo t, PonteiroItem *tabela);
void imprimeIntermed();
QuadLista * criaCodIntermed(PonteiroNo arvoreSintatica, PonteiroItem *tabela);
void liberaRegFimFuncao();
void empilhaParam();
void desempilhaParam();
void freeReg(char * reg);
void liberaListaQuadruplas();
int getEscopo(PonteiroItem *tabela, char *nomeVariavel, char *escopo);
#endif