#ifndef _COD_BINARIO_H_
#define _COD_BINARIO_H_

#include "global.h"
#include "codAssembly.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

void geraCodBinario(listaInst *inicioCodAssembly);
void imprimeTipo1(noInstrucoes* instrucao, FILE* arq);
void imprimeTipo2(noInstrucoes* instrucao, FILE* arq);
void imprimeTipo3(noInstrucoes* instrucao, FILE* arq);
void imprimeTipo4(noInstrucoes* instrucao, FILE* arq);
void imprimeBin6bits(int num, FILE * arq);
void imprimeImed14bits(int num, FILE* arq);
void imprimeImed20bits(int num, FILE * arq);
void imprimeImed26bits(int num, FILE * arq);


#endif 