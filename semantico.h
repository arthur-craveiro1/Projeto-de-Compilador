#ifndef _ANALISE_SEMANTICA_H_
#define _ANALISE_SEMANTICA_H_ 1

// talvez incluir 
//#include "global.h"
//#include "tabelaSimbolos.h"

extern int ocorreuErroSemantico;
/* percorre nó de declaracao */
void percorreDecl(PonteiroNo arvoreSintatica, PonteiroItem* tabelaHash, char* auxEscopo);

void percorreExp(PonteiroNo arvoreSintatica, PonteiroItem tabelaHash[], char escopo[]);

void percorreArvore(PonteiroNo arvoreSintatica, PonteiroItem* tabelaHash, char* escopo);

int buscaCorrespondente(PonteiroItem* tabelaHash, PonteiroNo arvoreSintatica, int indice, char* escopo);

void imprimeErroSemantico(int tipo, char* nome, int nLinha);

// testando aquii

#endif