#define MAX 211

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tabelaSimbolos.h"

// Funcao de alocacao, inicializacao e retorna Tabela de Simbolos
PonteiroItem* inicializaTabela(){
    int i;
    PonteiroItem* tabelaHash = (PonteiroItem*)malloc(MAX*sizeof(ITEM*));
    for(i = 0; i < MAX; i++){
        tabelaHash[i] = NULL;
    }
    return tabelaHash;
}

// Funcao para inserir um item na Tabela de Simbolos
void insereTabela(PonteiroItem tabelaHash[], tipoDECL tipoIdentificador, tipoTipo tipoDado, char nomeIdentificador[MAXLEXEMA], char escopo[MAXLEXEMA], int linha){
    PonteiroItem aux, auxAnterior;

    int indice = indHash(nomeIdentificador);
    int flag = 1;

    //debug
    //printf("\n");
    //printf("Tentando inserir: '%s' (Escopo: '%s')\n", nomeIdentificador, escopo);
    //printf("valor indice hash: %d", indice);
    
    if(tabelaHash[indice] == NULL){
        PonteiroItem novoItem = (PonteiroItem)malloc(sizeof(ITEM));
        novoItem->proximo = NULL;
        novoItem->linhas = NULL;
        strcpy(novoItem->escopo, escopo);
        // para linhas no lugar certo
        //printf("indice aqui do escopo: %s\n", arvoreSintatica->indiceEscopo);
        //strcpy(arvoreSintatica->indiceEscopo, escopo);
        //printf("indice aqui do escopo: %s\n", arvoreSintatica->indiceEscopo);
        strcpy(novoItem->nomeIdentificador, nomeIdentificador);
        novoItem->tipoDado = tipoDado;
        novoItem->tipoIdentificador = tipoIdentificador;

        adicionaLinha(novoItem, linha);

        tabelaHash[indice] = novoItem;
        novoItem->anterior = NULL;
    }
    //if (tabelaHash[indice] != NULL){
    else{
        //printf("ELSE\n");
        aux = tabelaHash[indice];
        //printf("indice aqui do escopo: %s\n", arvoreSintatica->indiceEscopo);
        //strcpy(arvoreSintatica->indiceEscopo, escopo);
        //printf("indice aqui do escopo: %s\n", arvoreSintatica->indiceEscopo);
        //printf("elementos aux: %d\n", aux->tipoDado);

        while(aux != NULL && flag == 1){
            //printf("WHILE\n");
            //printf("resultado da comparacao: %d %d %d\n", strcmp(aux->nomeIdentificador, nomeIdentificador), strcmp(aux->escopo, escopo), strcmp(aux->escopo, "global"));
            //printf("auxEscopo eh: %s e o escopo eh: %s e ID: %s\n", aux->escopo, escopo, nomeIdentificador);
            if(strcmp(aux->nomeIdentificador, nomeIdentificador) == 0 && (strcmp(aux->escopo, escopo) == 0 || strcmp(aux->escopo, "global") == 0)){
                printf("IF\n");
                //printf("valor linha 1 %d\n", linha);
                adicionaLinha(aux, linha);
                flag = 0;
            }
            else{
                auxAnterior = aux;
                aux = aux->proximo;
            }
        }

        if(flag != 0){
            PonteiroItem novoItem = (PonteiroItem)malloc(sizeof(ITEM));
            novoItem->proximo = NULL;
            novoItem->linhas = NULL;
            strcpy(novoItem->escopo, escopo);
            strcpy(novoItem->nomeIdentificador, nomeIdentificador);
            novoItem->tipoDado = tipoDado;
            novoItem->tipoIdentificador = tipoIdentificador;
            //printf("valor linha 2 %d\n", linha);
            adicionaLinha(novoItem, linha);

            auxAnterior->proximo = novoItem;
            novoItem->anterior = auxAnterior;
        }
    }
}

// Remove um item da tabela
void removeItem(PonteiroItem tabelaHash[], PonteiroItem num){
    unsigned int indice = indHash(num->nomeIdentificador);

    if(tabelaHash[indice] == num){
        if(num->proximo == NULL){
            tabelaHash[indice] = NULL;
        }
        else{
            tabelaHash[indice] = num->proximo;
            num->proximo->anterior = NULL;
        }
    }
    else{
        if(num->proximo == NULL){
            num->anterior->proximo = NULL;
        }
        else{
            num->proximo->anterior = num->anterior;
            num->anterior->proximo = num->proximo;
        }
    }
    free(num);
}

// Funcao de busca especifica na Analise Semantica quando encontra uma declaracao de expressao
// Assim, busca na tabela se aquele item encontrado na arvore, do tipo EXPRESSAO, ja foi declarado e assim ser usado
// Corresponde a chamadas de funcoes e uso de parametros ou variaveis
PonteiroItem procuraTabelaExp(PonteiroItem tabelaHash[], char identificador[], char escopo[], tipoEXP tipoIdentificador){
    unsigned int indice = indHash(identificador);

    PonteiroItem aux = tabelaHash[indice];

    tipoDECL tipoDeclara = tipoIdentificador == VetorK ? VetDeclK : VarDeclK;

    // Se for uma chamada de funcao, busca apenas declaracoes de funcoes
    if(tipoIdentificador == AtivK){
        // Busca na tabela de simbolos o nome correspondente
        while(aux != NULL){
            if(strcmp(identificador, aux->nomeIdentificador) == 0 && aux->tipoIdentificador == FunDeclK){
                break;
            }
            aux = aux->proximo;
        }
        // Se nao encontrar, retorna NULL e causara um erro semantico
        return aux;
    }

    // Busca na tabela de simbolos o nome correspondente
    while(aux != NULL){
        if(strcmp(identificador, aux->nomeIdentificador) == 0){
            // Se for um vetor, busca apenas declaracoes de vetores
            if(tipoDeclara == VetDeclK){
                if(aux->tipoIdentificador == VetDeclK || aux->tipoIdentificador == VetParamK){
                    if((strcmp(escopo, aux->escopo) == 0 || strcmp(aux->escopo, "global") == 0)){
                        break;
                    }
                }
            }
            // Se for uma variavel, busca apenas declaracoes de variaveis
            else{
                if(aux->tipoIdentificador == VarDeclK || aux->tipoIdentificador == VarParamK){
                    if((strcmp(escopo, aux->escopo) == 0 || strcmp(aux->escopo, "global") == 0)){
                        break;
                    }
                }
            }
        }
        aux = aux->proximo;
    }

    // Se nao encontrar, retorna NULL e causara um erro semantico
    return aux;
}

// Funcao especifica da Analise Semantica quando encontra uma declaracao de declaracao
PonteiroItem procuraTabela(PonteiroItem tabelaHash[], char identificador[], char escopo[], tipoDECL tipoIdentificador){
    unsigned int indice = indHash(identificador);

    PonteiroItem aux = tabelaHash[indice];

    //Verificar se o identificador existe na tabela como uma função
    if(tipoIdentificador == FunDeclK){
        while(aux != NULL){
            if(strcmp(identificador, aux->nomeIdentificador) == 0){
                break;
            }
            aux = aux->proximo;
        }
        return aux;
    }
    
    while(aux != NULL){
        if(strcmp(identificador, aux->nomeIdentificador) == 0){
            if((strcmp(escopo, aux->escopo) == 0 || strcmp(aux->escopo, "global") == 0)){
                break;
            }
            if(aux->tipoIdentificador == FunDeclK){
                break;
            }
        }
        aux = aux->proximo;
    }

    return aux;
}

// Funcao que desaloca os nos da Tabela
void liberaTabela(PonteiroItem tabelaHash[]){
    PonteiroItem aux1 = NULL;
    PonteiroLinha auxLinhas = NULL;

    for(int i = 0; i < MAX; i++){
        if(tabelaHash[i] != NULL){
            aux1 = tabelaHash[i];
            while(aux1->proximo != NULL){
                auxLinhas = aux1->linhas;

                while(auxLinhas->proximo != NULL){
                    auxLinhas = auxLinhas->proximo;
                    free(auxLinhas->anterior);
                }
                free(auxLinhas);

                aux1 = aux1->proximo;

                free(aux1->anterior);
            }
            free(aux1);
            tabelaHash[i] = NULL;
        }
    }
}

// Funcao que adiciona uma nova linha a um item na Tabela
void adicionaLinha(PonteiroItem num, int valorLinha){
    NOLINHA* novaLinha = (NOLINHA*)malloc(sizeof(NOLINHA));
    novaLinha->numLinha = valorLinha;
    novaLinha->proximo = NULL;
    novaLinha->anterior = NULL;

    PonteiroLinha aux = num->linhas;

    if(aux == NULL){
        num->linhas = novaLinha;
        return;
    }

    if(valorLinha == num->linhas->numLinha) return;
    if(num->proximo == NULL || valorLinha < num->proximo->linhas->numLinha){
        while(aux->proximo != NULL){
            aux = aux->proximo;
        }
    
        aux->proximo = novaLinha;
        novaLinha->anterior = aux;
    }
    else{
        adicionaLinha(num->proximo, valorLinha);
    }

    //printf("Adicionando linha %d para '%s' (escopo: '%s')\n", valorLinha, num->nomeIdentificador, num->escopo);

    return;
}

// Funcao que calcula hash para encontrar posicao do item na Tabela
unsigned indHash(char *str){
    unsigned long hash = 0, alpha = 1;
    char c;

    for(int i = strlen(str)-1; i >= 0; i--){
        c = str[i];
        hash += alpha*c;
        alpha = ((alpha << 4));
    }

    hash = hash % MAX;

    return hash;
}

void percorreLinhasArvore(PonteiroItem tabelaHash[], PonteiroNo raiz){
    
    if(raiz == NULL){
        return;
    }

    if(raiz->lexema != NULL){
        if(raiz->tipoDeclaracao == NuloDecl || raiz->tipoDeclaracao == ReturnVOID || raiz->tipoDeclaracao == VarDeclK || raiz->tipoDeclaracao == VetDeclK){
            int indice = indHash(raiz->lexema);
            if (indice >= 0 && indice < MAX && tabelaHash[indice] != NULL){
                PonteiroItem aux = tabelaHash[indice];
                
                /*
                if(raiz->numLinha <= tabelaHash[indice]->proximo->linhas->numLinha || tabelaHash[indice]->proximo == NULL){
                    adicionaLinha(tabelaHash[indice], raiz->numLinha);    
                }
                else {
                    adicionaLinha(tabelaHash[indice]->proximo, raiz->numLinha);
                }
                */
                adicionaLinha(tabelaHash[indice], raiz->numLinha);
            }
        }
    }

    //printf("%s\n", raiz->lexema);
    //printf("%s eh do tipo: %d\n", raiz->lexema, raiz->tipoDeclaracao);
    //printf("TIPO DECL: %d\n", raiz->tipoDeclaracao);
    //printf("linha que ele esta: %d\n", raiz->numLinha);

    for(int i = 0; i < 3; i++){
        percorreLinhasArvore(tabelaHash, raiz->filho[i]);
    }
    percorreLinhasArvore(tabelaHash, raiz->irmao);
}

/*
// Funcao para imprimir a tabela hash - Tabela de Simbolos
void imprimeTabela(PonteiroItem tabelaHash[]){
    PonteiroItem aux = NULL;
    PonteiroLinha auxLinhas = NULL;

    printf("========== Tabela de Simbolos ==========\n");

    for (int i = 0; i < MAX; i ++){
        if(tabelaHash[i] != NULL){
            aux = tabelaHash[i];
            while(aux != NULL){
                printf("Nome: %s\n", aux->nomeIdentificador);

                if(aux->tipoIdentificador != FunDeclK)
                    printf("Escopo: %s\n", aux->escopo);

                if(aux->tipoDado == tipo_Int){
                    printf("Tipo de dado: INT\n");
                }
                else{
                    printf("Tipo de dado: VOID\n");
                }

                if(aux->tipoIdentificador == VarDeclK){
                    printf("Tipo de identificador: VAR\n");
                }
                else if(aux->tipoIdentificador == FunDeclK){
                    printf("Tipo de identificador: FUN\n");
                }
                else if(aux->tipoIdentificador == VetDeclK){
                    printf("Tipo de identificador: VET\n");
                }
                else{
                    printf("Tipo de identificador: PARAM\n");
                }

                printf("Linhas: ");
                auxLinhas = aux->linhas;
                while(auxLinhas != NULL){
                    printf("%d ", auxLinhas->numLinha);
                    auxLinhas = auxLinhas->proximo;
                }
                
                printf("\n\n");
                aux = aux->proximo;
            }
        }
    }
}
*/


// Funcao de imprimir a Tabela formatada
void imprimeTabela(PonteiroItem tabelaHash[]){
    PonteiroItem aux = NULL;
    PonteiroLinha auxLinhas = NULL;
    FILE* arquivoResultado = fopen("Resultados/tabelaDeSimbolos.txt", "w");

    if(arquivoResultado == NULL){
        printf("Erro ao criar arquivo de resultados!\n");
        return;
    }

    fprintf(arquivoResultado, "================================ Tabela de Simbolos =============================\n");
    fprintf(arquivoResultado, "=================================================================================\n");
    fprintf(arquivoResultado, "| %-20s | %-10s | %-10s | %-15s | %-11s|\n", 
           "       Nome ID      ",
           "  Escopo  ", 
           "Tipo Dado", 
           "    Tipo ID   ", 
           "  Linhas  ");
    fprintf(arquivoResultado, "=================================================================================\n");

    for (int i = 0; i < MAX; i++){
        if (tabelaHash[i] != NULL){
            aux = tabelaHash[i];
            while (aux != NULL) {
                // Formatação dos dados em colunas
                char tipoDadoStr[10];
                sprintf(tipoDadoStr, "%s", (aux->tipoDado == tipo_Int) ? "INT" : "VOID");
                //teste
                //if(strcmp("i", aux->nomeIdentificador) == 0){
                //    printf("prox: %s e escopo: %s\n", aux->proximo->nomeIdentificador, aux->proximo->escopo);
                //}
                char tipoIdentificadorStr[15];
                if (aux->tipoIdentificador == VarDeclK){
                    sprintf(tipoIdentificadorStr, "VARIAVEL");
                } else if (aux->tipoIdentificador == FunDeclK){
                    sprintf(tipoIdentificadorStr, "FUNCAO");
                } else if (aux->tipoIdentificador == VetDeclK){
                    sprintf(tipoIdentificadorStr, "VETOR");
                } else {
                    sprintf(tipoIdentificadorStr, "PARAMETRO");
                }

                // Linhas (formato condensado)
                char linhasStr[100] = "";
                auxLinhas = aux->linhas;
                while (auxLinhas != NULL) {
                    char temp[10];
                    sprintf(temp, "%d ", auxLinhas->numLinha);
                    strcat(linhasStr, temp);
                    auxLinhas = auxLinhas->proximo;
                }

                // Imprime a linha formatada
                if (aux->tipoIdentificador != FunDeclK) {
                    fprintf(arquivoResultado, "| %-20s | %-10s | %-10s | %-15s | %-11s|\n", 
                           aux->nomeIdentificador, 
                           aux->escopo, 
                           tipoDadoStr, 
                           tipoIdentificadorStr, 
                           linhasStr);
                } else {
                    // Funções não têm escopo (ou têm escopo global)
                    fprintf(arquivoResultado, "| %-20s | %-10s | %-10s | %-15s | %-11s|\n", 
                           aux->nomeIdentificador, 
                           "GLOBAL", 
                           tipoDadoStr, 
                           tipoIdentificadorStr, 
                           linhasStr);
                }

                aux = aux->proximo;
            }
        }
    }
    fprintf(arquivoResultado, "=================================================================================\n");
    fclose(arquivoResultado);
}


// Funcao que busca qualquer tipo de declaracao com o mesmo nome
PonteiroItem procuraTabelaQualquer(PonteiroItem tabelaHash[], char identificador[], char escopo[]){
    unsigned int indice = indHash(identificador);

    PonteiroItem aux = tabelaHash[indice];

    while(aux != NULL){
        if(strcmp(identificador, aux->nomeIdentificador) == 0){
            if((strcmp(escopo, aux->escopo) == 0 || strcmp(aux->escopo, "global") == 0)){
                break;
            }
        }
        aux = aux->proximo;
    }

    return aux;
}
