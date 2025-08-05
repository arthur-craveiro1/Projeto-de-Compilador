#ifndef _TABELA_SIMBOLOS_H_
#define _TABELA_SIMBOLOS_H_ 1

#include "global.h"

typedef struct noLinha{
    int numLinha; // Valor da linha
    struct noLinha *proximo, *anterior;
} NOLINHA;

typedef struct item{
    tipoDECL tipoIdentificador; // Variavel ou funcao
    tipoTipo tipoDado; // Inteiro ou void
    char nomeIdentificador[MAXLEXEMA]; // Id no maximo 25 caracteres
    char escopo[MAXLEXEMA]; // Nome do escopo em que a variavel esta
    NOLINHA *linhas; // Lista encadeada para o valor das linhas
    struct item *proximo, *anterior; // Lista encadeada para tratamento de colisoes
} ITEM;

typedef ITEM* PonteiroItem;
typedef NOLINHA* PonteiroLinha;

// Inicializa a tabela com valores default
PonteiroItem* inicializaTabela();

// Insere um item na tabela de simbolos
void insereTabela(PonteiroItem tabelaHash[], tipoDECL tipoIdentificador, tipoTipo tipoDado, char nomeIdentificador[MAXLEXEMA], char escopo[MAXLEXEMA], int linha);

// Remove um item da tabela
void removeItem(PonteiroItem tabelaHash[], PonteiroItem num);

// Procura um item na tabela, para Analise Semantica de declaracoes
PonteiroItem procuraTabela(PonteiroItem tabelaHash[], char identificador[], char escopo[], tipoDECL tipoIdentificador);

// Libera memoria alocada para a tabela
void liberaTabela(PonteiroItem tabelaHash[]);

// Adiciona uma linha na lista encadeada de linhas
void adicionaLinha(PonteiroItem num, int valorLinha);

// Encontra valor do indice da tabela
unsigned indHash(char *str);

// Para linhas
void percorreLinhasArvore(PonteiroItem tabelaHash[], PonteiroNo raiz);

// Imprime tabela
void imprimeTabela(PonteiroItem tabelaHash[]);

// Procura um item na tabela de simbolos, para Analise Semantica de expressoes
PonteiroItem procuraTabelaExp(PonteiroItem tabelaHash[], char identificador[], char escopo[], tipoEXP tipoIdentificador);

//PonteiroItem buscaItemTabelaFunc(PonteiroItem tabelaHash[], char* lexema);

//PonteiroItem buscaItemTabelaId(PonteiroItem tabelaHash[], char* nomeIdentificador);

PonteiroItem procuraTabelaQualquer(PonteiroItem tabelaHash[], char identificador[], char escopo[]);

#endif