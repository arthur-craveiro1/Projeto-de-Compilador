#ifndef CODASSEMBLY_H
#define CODASSEMBLY_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include "codInterm.h"
#include "global.h"

// Conjunto de todas as instrucoes do processador
typedef enum {
    inst_add,  inst_addi,  inst_sub,  inst_subi,  inst_mult,  inst_div,  inst_and,  inst_or,  inst_andi,  inst_ori,  inst_nor,  inst_xnor,  inst_loadImediato, inst_load,
    inst_store, inst_X, inst_Y, inst_move,  inst_halt,  inst_nops,  inst_beq,  inst_bne,  inst_bgt,  inst_bge,  inst_blt,  inst_ble,  inst_jump,  inst_jumpreg,  inst_jal, 
    inst_in,  inst_out
} instrucoesAssembly;

typedef enum {
    b_seq, b_sne, b_sgt, b_sge, b_slt, b_sle
} inst_branches;

typedef enum {
    $zero,  $t0,  $t1,  $t2,  $t3,  $t4,  $t5,  $t6,  $t7,  
    $t8,  $t9,  $t10,  $t11, $t12, $t13, $t14, $t15, $t16, 
    $t17, $t18, $t19, $t20, $t21, $t22, $t23, $t24, $t25, 
    $t26, $ret, $ptrFrame, $topoPRegs, $pcAux
} registradores;

typedef struct noVar {
    int memLoc;
    int tipo; // 0 para variaveis, 1 para vetor
    int tamanho;
    char * nome;
    struct noVar * prox;
} noVar;

typedef struct noEscopo {
    int posAtualMem;
    char * nome;
    noVar * listaVar;
    struct noEscopo * prox;
} noEscopo;

typedef struct noLabel {
    int nLinha;
    union {
        char * nomeFunc;
        int enderecoLabel;
    } info;
    int tipo; // 0 para label de funcao, 1 para label de salto
    struct noLabel * prox;
} noLabel;

typedef struct listaEscopo {
    noEscopo * inicio;
    noEscopo * fim;
} listaEscopo;

typedef struct noInstrucoes {
    instrucoesAssembly inst;
    registradores rB;
    registradores rC;
    registradores rA;
    union {
        int imediato;
        char * endereco;
    } valRegs;
    int tipoInst;
    struct noInstrucoes * prox;
} noInstrucoes;

typedef struct {
    noInstrucoes * inicio;
    noInstrucoes * fim;
} listaInst;

typedef struct parametro {
    registradores endReg;
    struct parametro * prox;
} parametro;

/* Funções expostas para uso externo */

registradores getNumReg(char * reg);
int getNumLabel(char* nomeLabel);
listaInst* criaCodAssembly(QuadLista *inicioQuadruplas);
int getMemLoc(char* escopo, char* nome);
void insereTipo1(instrucoesAssembly operacao, registradores rd, registradores rs, registradores rt);
void insereTipo2(instrucoesAssembly operacao, registradores rd, registradores rs, int imed14);
void insereTipo3(instrucoesAssembly operacao, registradores rs_rd, int imed20);
void insereTipo4(instrucoes operacao, int imed26);
void imprimeCodAssembly();
void insereVet(char * escopo, char * nome, int tamanho);
void insereVar(char *escopo, char *nome);
void matching(noInstrucoes * inicio);
void criaLabel(char *nomeLabel);
void insereFuncNome(char * nomeFuncao);
void matchingFunc(noInstrucoes * inicio);
void insereParam(registradores endReg);
void popParam();
int getLinhaFunc(char * nomeFunc);
void insereJumpMain();

#endif // CODBINARIO_H
