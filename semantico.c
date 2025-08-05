#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tabelaSimbolos.h"
#include "semantico.h"
#include "global.h"


int ocorreuErroSemantico = 0;

// Funcoes que percorrem a Arvore Sintatica e adiciona itens de declaracao (variaveis e funcoes) na Tabela de Simbolos

// Funcao que percorre a Arvore Sintatica e chama funcoes para adicionar itens de declaracao na Tabela
void percorreDecl(PonteiroNo arvoreSintatica, PonteiroItem* tabelaHash, char* auxEscopo){
    tipoTipo tipo;
    PonteiroNo auxNo = NULL;
    PonteiroItem auxItem = NULL;

    strcpy(arvoreSintatica->indiceEscopo, auxEscopo);

    //Verifica se o no atual e uma declaracao de funcao
    if(arvoreSintatica->tipoDeclaracao == FunDeclK){
        tipo = strcmp(arvoreSintatica->lexema, "INT") == 0 ? tipo_Int : tipo_Void;
        strcpy(auxEscopo, arvoreSintatica->filho[1]->lexema);
    
        //Verifica se a funcao ja foi declarada
        if(buscaCorrespondente(tabelaHash, arvoreSintatica, 1, auxEscopo) == 1){
            insereTabela(tabelaHash, arvoreSintatica->tipoDeclaracao, tipo, arvoreSintatica->filho[1]->lexema, auxEscopo, arvoreSintatica->numLinha);
        }
        
        //Verifica se a funcao tem parametros
        if(arvoreSintatica->filho[0]->tipoDeclaracao != ParamVoid){
            auxNo = arvoreSintatica->filho[0];
            //Se sim, adiciona os parametros na tabela de simbolos
            while(auxNo != NULL){
                //Verifica se o parametro ja foi declarado
                if(buscaCorrespondente(tabelaHash, auxNo, 0, auxEscopo) == 1){
                    //Verifica se o parametro eh do tipo inteiro
                    if(strcmp(auxNo->lexema, "INT") == 0){
                        strcpy(auxEscopo, arvoreSintatica->filho[1]->lexema);
                        //debug 
                        //printf("lexema: %s\n", arvoreSintatica->filho[0]->lexema);
                        insereTabela(tabelaHash, auxNo->tipoDeclaracao, tipo_Int, auxNo->filho[0]->lexema, auxEscopo, arvoreSintatica->numLinha);
                    }
                    else{
                        imprimeErroSemantico(DeclVoidVar, auxNo->filho[0]->lexema, auxNo->filho[0]->numLinha);
                    }
                }

                auxNo = auxNo->irmao;
            }
        }
    }
    //Verifica se o no atual e uma declaracao de variavel ou vetor
    else if((arvoreSintatica->tipoDeclaracao == VarDeclK) || (arvoreSintatica->tipoDeclaracao == VetDeclK)){
        //printf("ESTOU AQUI\n");
        if(buscaCorrespondente(tabelaHash, arvoreSintatica, 0, auxEscopo) == 1){
            //Verifica se a variavel eh do tipo inteiro
            if(strcmp(arvoreSintatica->lexema, "INT") == 0){
                // debug
                //printf("lexema: %s\n", arvoreSintatica->filho[0]->lexema);
                insereTabela(tabelaHash, arvoreSintatica->tipoDeclaracao, tipo_Int, arvoreSintatica->filho[0]->lexema, auxEscopo, arvoreSintatica->numLinha);
            }
            else{
                imprimeErroSemantico(DeclVoidVar, arvoreSintatica->filho[0]->lexema, arvoreSintatica->filho[0]->numLinha);
            }
        }
    }
}

void chamadaFunc(PonteiroNo arvoreSintatica, PonteiroItem tabelaHash[], char escopo[]){
    PonteiroItem auxItem = NULL;

    strcpy(arvoreSintatica->indiceEscopo, escopo);

    //Verificar se o no atual eh uma chamada de funcao
    if(arvoreSintatica->tipoExpressao == AtivK){
        //Verificar se a funcao foi declarada
        if((auxItem = procuraTabelaExp(tabelaHash, arvoreSintatica->lexema, escopo, arvoreSintatica->tipoExpressao)) == NULL){
            printf("Tipo: %d", arvoreSintatica->tipoDeclaracao);
            imprimeErroSemantico(FuncaoNaoDeclarada, arvoreSintatica->lexema, arvoreSintatica->numLinha);
        }
        else{
            adicionaLinha(auxItem, arvoreSintatica->numLinha);
        }
    }
    else if(arvoreSintatica->tipoExpressao == IdK){
        //Verificar se a variavel foi declarada
        
        int indice = indHash(arvoreSintatica->lexema);
        PonteiroItem auxItem = tabelaHash[indice];

        while(auxItem != NULL){
            if(strcmp(auxItem->nomeIdentificador, arvoreSintatica->lexema) == 0 && auxItem->tipoIdentificador == FunDeclK){
                imprimeErroSemantico(ChamadaFuncao, arvoreSintatica->lexema, arvoreSintatica->numLinha);
                return;
            }
            if((strcmp(auxItem->nomeIdentificador, arvoreSintatica->lexema) == 0) && (strcmp(auxItem->escopo, escopo) == 0 || strcmp(auxItem->escopo, "global") == 0)){
                
                adicionaLinha(auxItem, arvoreSintatica->numLinha);
                return;
            }
            auxItem = auxItem->proximo;
        }

        imprimeErroSemantico(VarNaoDeclarada, arvoreSintatica->lexema, arvoreSintatica->numLinha);
        //aqui poderia ser isso - Variavel nao foi declarada
        // erroSemantico(1);
        //imprimeErroSemantico(1, arvoreSintatica->lexema, arvoreSintatica->numLinha);
    }
}

// Funcao que percorre a Arvore Sintatica e chama as funcoes para verificar erros com as expressoes
void percorreExp(PonteiroNo arvoreSintatica, PonteiroItem tabelaHash[], char escopo[]){
    PonteiroNo auxNo = NULL;
    PonteiroItem auxItem = NULL;
    // atencao com o tipo declaracao foi alterado
    tipoEXP tipo = arvoreSintatica->tipoExpressao;
    strcpy(arvoreSintatica->indiceEscopo, escopo);
    //Verifica se o no atual eh um uso de variavel
    if(tipo == IdK){
        //Verifica se a variavel foi declarada
        if((auxItem = procuraTabelaExp(tabelaHash, arvoreSintatica->lexema, escopo, arvoreSintatica->tipoExpressao)) == NULL){
            if(procuraTabelaExp(tabelaHash, arvoreSintatica->lexema, escopo, AtivK) != NULL)
                imprimeErroSemantico(ChamadaFuncao, arvoreSintatica->lexema, arvoreSintatica->numLinha);
            else
                imprimeErroSemantico(VarNaoDeclarada, arvoreSintatica->lexema, arvoreSintatica->numLinha);
        }
        else{
            //Adiciona a linha na lista de linhas do item
            adicionaLinha(auxItem, arvoreSintatica->numLinha);
        }
    }
    //Verifica se o no atual eh uma chamada de funcao
    else if(tipo == AtivK){
        //Verifica se a funcao foi declarada
        if((auxItem = procuraTabelaExp(tabelaHash, arvoreSintatica->lexema, escopo, arvoreSintatica->tipoExpressao)) == NULL){
            imprimeErroSemantico(FuncaoNaoDeclarada, arvoreSintatica->lexema, arvoreSintatica->numLinha);
        }
        else{
            //Adiciona a linha na lista de linhas do item
            adicionaLinha(auxItem, arvoreSintatica->numLinha);
        }
        
        PonteiroNo filhoFunc = arvoreSintatica->filho[0];
        while(filhoFunc != NULL){
            if(filhoFunc->filho[0] != NULL){
                percorreArvore(filhoFunc, tabelaHash, escopo);
            }
            else{
                chamadaFunc(filhoFunc, tabelaHash, escopo);
            }
            filhoFunc = filhoFunc->irmao;
        }

    }
    //Verifica se o no atual eh uma expressao de atribuicao
    else if(tipo == AssignK){
        //Verifica se existe uma funcao sendo atribuida a uma variavel
        if(arvoreSintatica->filho[1]->tipoExpressao == AtivK){
            auxItem = procuraTabelaExp(tabelaHash, arvoreSintatica->filho[1]->lexema, escopo, arvoreSintatica->filho[1]->tipoExpressao);
            /* Se aqui o resultado for nulo, entao a funcao nao foi declarada e ira cair 
            em uma outra verificacao de erro */
            if(auxItem != NULL){
                //Verifica se a funcao eh do tipo void
                if(auxItem->tipoDado == tipo_Void){
                    imprimeErroSemantico(AtribFuncVoid, arvoreSintatica->filho[1]->lexema,arvoreSintatica->filho[1]->numLinha);
                }
            }
        }
    }
    else if(tipo == VetorK){
        //Verifica se o vetor foi declarado
        if((auxItem = procuraTabelaExp(tabelaHash, arvoreSintatica->lexema, escopo, arvoreSintatica->tipoExpressao)) == NULL){
            imprimeErroSemantico(VetorNaoDeclarado, arvoreSintatica->lexema, arvoreSintatica->numLinha);
        }
        else{
            //Adiciona a linha na lista de linhas do item
            adicionaLinha(auxItem, arvoreSintatica->numLinha);
        }
    }
}

// Funcao que percorre a Arvore Sintatica
void percorreArvore(PonteiroNo arvoreSintatica, PonteiroItem* tabelaHash, char* escopo){
    tipoTipo tipo;
    PonteiroNo auxNo = NULL;
    PonteiroItem auxItem = NULL;

    char auxEscopo[MAXLEXEMA];

    strcpy(auxEscopo, escopo);

    if(arvoreSintatica == NULL){
        return;
    }

    //Verifica se o no atual e uma declaracao de funcao
    if(arvoreSintatica->tipo == DECLARACAO){
        percorreDecl(arvoreSintatica, tabelaHash, auxEscopo);
    }

    //Verifica se o no atual e uma expressao
    if(arvoreSintatica->tipo == EXPRESSAO){
        percorreExp(arvoreSintatica, tabelaHash, auxEscopo);
    }

    //Necessario pois a arvore ja foi percorrida dentro da funcao percorrerExp
    if(arvoreSintatica->tipoExpressao != AtivK){
        //Percorre os filhos do no atual
        for(int i = 0; i < 3; i++){
            if(arvoreSintatica->filho[i] != NULL){
                percorreArvore(arvoreSintatica->filho[i], tabelaHash, auxEscopo);
            }
        }
    }

    //Percorre o irmao do no atual

    if(strcmp(escopo, "global") == 0)
        percorreArvore(arvoreSintatica->irmao, tabelaHash, escopo);
    else
        percorreArvore(arvoreSintatica->irmao, tabelaHash, auxEscopo);

}

// Funcao que faz a verificacao se ha declaracao de uma funcao ou variavel ja existe
int buscaCorrespondente(PonteiroItem* tabelaHash, PonteiroNo arvoreSintatica, int indice, char* escopo){
    PonteiroItem auxItem = NULL;
    
    if((auxItem = procuraTabela(tabelaHash, arvoreSintatica->filho[indice]->lexema, escopo, arvoreSintatica->tipoDeclaracao)) == NULL){
        return 1;
    }
    
    tipoDECL tipoItem = auxItem->tipoIdentificador;
    tipoDECL tipoArvore = arvoreSintatica->tipoDeclaracao;

    if(tipoItem == FunDeclK && tipoArvore == FunDeclK){
        imprimeErroSemantico(DeclFuncExiste, arvoreSintatica->filho[indice]->lexema, arvoreSintatica->filho[indice]->numLinha);
    }
    //Nessa verificação é preciso analisar o escopo, pois é possível declarar uma variável com o mesmo nome em escopos diferentes
    else if((tipoItem == VetDeclK || tipoItem == VarDeclK || tipoItem == VarParamK || tipoItem == VetParamK) && (tipoArvore == VetDeclK || tipoArvore == VarDeclK || tipoArvore == VarParamK || tipoArvore == VetParamK)){
        if((strcmp(auxItem->escopo, escopo) != 0) && ((strcmp(auxItem->escopo, "global") != 0)))
            return 1;
        
        imprimeErroSemantico(DeclVarExiste, arvoreSintatica->filho[indice]->lexema, arvoreSintatica->filho[indice]->numLinha);
    }
    else if((tipoItem == VetDeclK || tipoItem == VarDeclK || tipoItem == VarParamK || tipoItem == VetParamK) && tipoArvore == FunDeclK){
        imprimeErroSemantico(DeclFuncVar, arvoreSintatica->filho[indice]->lexema, arvoreSintatica->filho[indice]->numLinha);
    }
    else if ( tipoItem == FunDeclK && (tipoArvore == VetDeclK || tipoArvore == VarDeclK || tipoArvore == VarParamK || tipoArvore == VetParamK)){
        imprimeErroSemantico(DeclVarFunc, arvoreSintatica->filho[indice]->lexema, arvoreSintatica->filho[indice]->numLinha);
    }

    return 0;
}

// moodficar para ja atender os cases direto

// Funcao para os Erros Semanticos
/*void imprimeErroSemantico(erroSemantico erro, char* nome, int linha){
    ocorreuErroSemantico++;

    printf("Erro Semantico na linha: %d", linha);

    switch(erro){
        case DeclVoidVar:
        printf(": Variavel '%s' declarada como void\n\n", nome);
        break;

        case DeclFuncExiste:
        printf(": Funcao '%s' ja declarada\n\n", nome);
        break;

        case DeclVarExiste:
        printf(": Variavel '%s' ja declarada\n\n", nome);
        break;

        case DeclFuncVar:
        printf(": Identificador '%s' declarado como variavel\n\n", nome);
        break;

        case DeclVarFunc:
        printf(": Identificador '%s' declarado como funcao\n\n", nome);
        break;

        case VarNaoDeclarada:
        printf(": Variavel '%s' nao declarada\n\n", nome);
        break;

        case FuncaoNaoDeclarada:
        printf(": Funcao '%s' nao declarada\n\n", nome);
        break;

        case AtribFuncVoid:
        printf(": Atribuicao invalida: funcao '%s' do tipo void \n\n", nome);
        break;

        case FuncMainNaoDeclarada:
        printf(": Funcao main nao declarada\n\n", nome);
        break;

        case VetorNaoDeclarado:
        printf(": Vetor '%s' nao declarada\n\n", nome);
        break;

        case ChamadaFuncao:
        printf(": Chamada de funcao '%s' invalida, usar os ()\n\n", nome);
        break;
    }
}
*/

// forma antiga para tratar erros semanticos
void imprimeErroSemantico(int tipo, char* lexema, int nLinha){

    printf("\nErro semantico na linha %d\n", nLinha);
    switch(tipo){
        case 5:  printf("Erro tipo 1: '%s' nao foi declarada no escopo!\n", lexema); 
        break;
        case 9:  printf("Erro tipo 1: '%s' nao foi declarada no escopo!\n", lexema); 
        break;
        case 7:  printf("Erro tipo 2: Atribuicao invalida de variavel, '%s' retorna void!\n", lexema);
        break;
        case 0:  printf("Erro tipo 3: Declaracao invalida da seguinte variavel '%s'!\n", lexema);
        break;
        case 1:  printf("Erro tipo 4: Declaracao duplicada da variavel '%s', foi declarada previamente!\n", lexema);
        break;
        case 2:  printf("Erro tipo 4: Declaracao duplicada da variavel '%s', foi declarada previamente!\n", lexema);
        break;
        case 6:  printf("Erro tipo 5: Chamada de funcao nao declarada '%s'!\n", lexema);
        break;
        case 8:  printf("Erro tipo 6: A funcao main() nao foi declarada!\n");
        break;
        case 3:  printf("Erro tipo 7: Declaracao duplicada de '%s', ja foi declarada como funcao!\n", lexema);
        break;
        case 4:  printf("Erro tipo 7: Declaracao duplicada de '%s', ja foi declarada como funcao!\n", lexema);
        break;
        case 10:  printf("Erro tipo 7: Declaracao duplicada de '%s', ja foi declarada como funcao!\n", lexema);
        break;
        default: return;
    }
}