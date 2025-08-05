#include "codBinario.h"
#include "codAssembly.h"
#include "global.h"
#include <string.h>

//FILE* arq = NULL;

void geraCodBinario(listaInst *inicioCodAssembly){
    FILE* arq = fopen("Resultados/codBinario.txt", "w");
    if(arq == NULL){
        printf("Erro ao abrir arquivo de saida\n");
        return;
    }

    noInstrucoes* aux = inicioCodAssembly->inicio;

    while(aux != NULL){
        switch(aux->tipoInst){
            case 1:
                imprimeTipo1(aux, arq);
            break;
            case 2:
                imprimeTipo2(aux, arq);
            break;
            case 3:
                imprimeTipo3(aux, arq);
            break;
            case 4:
                imprimeTipo4(aux, arq);
                break;
        default:
        break;
        }
        aux = aux->prox;
    }
    fclose(arq);
}

void imprimeTipo1(noInstrucoes* instrucao, FILE* arq){
    switch(instrucao->inst){
        case inst_add:
        fprintf(arq, "000000");
        break;
        case inst_sub:
        fprintf(arq, "000010");
        break;
        case inst_mult:
        fprintf(arq, "000100");
        break;
        case inst_div:
        fprintf(arq, "000101");
        break;
        case inst_and:
        fprintf(arq, "000110");
        break;
        case inst_or:
        fprintf(arq, "000111");
        break;
        case inst_nor:
        fprintf(arq, "001010");
        break;
        case inst_xnor:
        fprintf(arq, "001011");
        break;
        case inst_jumpreg:
        fprintf(arq, "011011");
        break;
        default:
        printf("Erro na geracao do codigo binario");
        break;
    }
    imprimeBin6bits(instrucao->rA, arq);
    imprimeBin6bits(instrucao->rB, arq);
    imprimeBin6bits(instrucao->rC, arq);
    fprintf(arq, "00000000");
    fprintf(arq, "\n");
}

void imprimeTipo2(noInstrucoes* instrucao, FILE* arq){
    imprimeBin6bits(instrucao->inst, arq);
    imprimeBin6bits(instrucao->rA, arq);
    imprimeBin6bits(instrucao->rB, arq);
    imprimeImed14bits(instrucao->valRegs.imediato, arq);
    fprintf(arq, "\n");
}

void imprimeTipo3(noInstrucoes* instrucao, FILE* arq){
    imprimeBin6bits(instrucao->inst, arq);
    imprimeBin6bits(instrucao->rA, arq);
    imprimeImed20bits(instrucao->valRegs.imediato, arq);
    fprintf(arq, "\n");
}

void imprimeTipo4(noInstrucoes* instrucao, FILE* arq){
    imprimeBin6bits(instrucao->inst, arq);
    imprimeImed26bits(instrucao->valRegs.imediato, arq);
    fprintf(arq, "\n");
}

void imprimeImed14bits(int num, FILE* arq){
    num = num & 0x3FFF;

    char binario[15];
    for (int i = 13; i >= 0; i--) {
        binario[13 - i] = (num & (1 << i)) ? '1' : '0';
    }
    binario[14] = '\0';

    fprintf(arq, "%s", binario);
}

void imprimeImed26bits(int num, FILE * arq){
    num = num & 0x3FFFFFF;

    char binario[27];
    for (int i = 25; i >= 0; i--) {
        binario[25 - i] = (num & (1 << i)) ? '1' : '0';
    }
    binario[26] = '\0';

    fprintf(arq, "%s", binario);
}

void imprimeImed20bits(int num, FILE * arq){
    num = num & 0xFFFFF;

    char binario[21];
    for (int i = 19; i >= 0; i--) {
        binario[19 - i] = (num & (1 << i)) ? '1' : '0';
    }
    binario[20] = '\0';

    fprintf(arq, "%s", binario);
}

void imprimeBin6bits(int num, FILE * arq){
    num = num & 0b111111;

    char binario[7];
    for (int i = 5; i >= 0; i--) {
        binario[5 - i] = (num & (1 << i)) ? '1' : '0';
    }
    binario[6] = '\0';

    fprintf(arq, "%s", binario);
}