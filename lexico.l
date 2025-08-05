%{
//#include <stdio.h>
#include <strings.h>
#include <string.h>
//#include <stdlib.h>
#include "sintatico.tab.h"
#include "global.h"
#include "tabelaSimbolos.h"

extern FILE *yyin;

void abrirArq();

int contLinha = 1;
char stringAux[500];
char auxNome[MAXLEXEMA];
char id[MAXLEXEMA];
//int primeiraVez = 1;

int tabelaNomes(enum yytokentype *token);
//void copiar(FILE* velho);
//void imprimeTela(char palavra[]);

int indPilha = -1;
char pilha[4][MAXLEXEMA];

// talvez nao use, mas vou deixar aqui por enquanto
int contErros = 0;
char erros[100][100];
char* valorVal;

%}

%option noyywrap

digito[0-9]
letra[a-zA-Z]
ID {letra}{letra}*
NUM {digito}{digito}*
espacoVazio[ \t]
nomeERRO ({digito}+{letra}+|{letra}+{digito}{letra}*|{letra}+{digito}+)

%%

"else" {return ELSE;}
"if" {return IF;}
"int" {return INT;}
"return" {return RETURN;}
"void" {return VOID;}
"while" {return WHILE;}

"+" {return SOMA;}
"-" {return SUB;}
"*" {return MULT;}
"/" {return DIV;}
"<" {return MENOR;}
">" {return MAIOR;}
"<=" {return MEOI;}
">=" {return MAOI;}
"==" {return IGUAL;}
"!=" {return DIF;}
"=" {return ATRI;}
";" {return PVIR;}
"," {return VIR;}
"(" {return APAR;}
")" {return FPAR;}
"[" {return ACOL;}
"]" {return FCOL;}
"{" {return AKEY;}
"}" {return FKEY;}
<<EOF>> {return EOF;}

{espacoVazio} {/* Ignora entradas com espacos e tabulacoes*/}

"/*" {
	char i = input();
	while(i!= EOF){
		if(i == EOF) return ERRO;
		if(i == '\n') contLinha++;
		if(i == '*'){
			if(input()=='/') break;
			}
		i = input();
	}
}

\n {
	contLinha++;
	//printf("\n");
}

{NUM} {
	indPilha++;
	strcpy(pilha[indPilha], yytext);
	return NUM;
}

{ID} {
	enum yytokentype token;
	if((tabelaNomes(&token)) == 0){
		token = ID;
	}

	if(token == ID){
		indPilha++;
		for(int i = 0; i < MAXLEXEMA; i++){
			pilha[indPilha][i] = 0;
		}
		strcpy(pilha[indPilha], yytext);
		//debug
		//printf("TESTANDO O YYTEXT AQUI: %s\n", yytext);
		//printf("ESTOU PRINTANDO O PILHA[INDPILHA AQUI]: %s\n", pilha[indPilha]);

	} 
	return token;
}

{nomeERRO} {
	snprintf(erros[contErros], sizeof(erros[contErros]), "Erro lexico na linha %d: Nome errado '%s'", contLinha, yytext);
    contErros++;
    return NOMERR;
}

. {
	snprintf(erros[contErros], sizeof(erros[contErros]), "Erro lexico na linha %d: '%s'", contLinha, yytext);
    contErros++;
    return ERRO;
}

%%

// Funcao que verifica se ID eh uma palavra reservada (linguagem c-)
int tabelaNomes(enum yytokentype *token){
	char aux[20];
	int flag = 0;

	if(strcmp(yytext, "if") == 0){
		strcpy(aux, "if");
		*token = IF;
		flag = 1;
	}
	else if(strcmp(yytext, "int") == 0){
		strcpy(aux, "int");
		*token = INT;
		flag = 1;
	}
	else if(strcmp(yytext, "else") == 0){
		strcpy(aux, "else");
		*token = ELSE;
		flag = 1;
	}
	else if(strcmp(yytext, "return") == 0){
		strcpy(aux, "return");
		*token = RETURN;
		flag = 1;
	}
	else if(strcmp(yytext, "void") == 0){
		strcpy(aux, "void");
		*token = VOID;
		flag = 1;
	}
	else if(strcmp(yytext, "while") == 0){
		strcpy(aux, "while");
		*token = WHILE;
		flag = 1;
	}

	return flag;
}

void abrirArq(const char *nomeArquivo){
	//printf("Tentando abrir o arquivo: %s\n", nomeArquivo);
	yyin = fopen(nomeArquivo, "r");
	if (!yyin){
		perror("Erro ao abrir o arquivo");
		exit(1);
	}
}

void imprimirToken(int token){
	switch(token){
		case ELSE: printf("ELSE "); break;
		case IF: printf("IF "); break;
		case INT: printf("INT "); break;
		case RETURN: printf("RETURN "); break;
		case VOID: printf("VOID "); break;
		case WHILE: printf("WHILE "); break;
		case SOMA: printf("SOMA "); break;
		case SUB: printf("SUB "); break;
		case MULT: printf("MULT "); break;
		case DIV: printf("DIV "); break;
		case MENOR: printf("MENOR "); break;
		case MAIOR: printf("MAIOR "); break;
		case MEOI: printf("MEOI "); break;
		case MAOI: printf("MAOI "); break;
		case IGUAL: printf("IGUAL "); break;
		case DIF: printf("DIF "); break;
		case ATRI: printf("ATRI "); break;
		case PVIR: printf("PVIR "); break;
		case VIR: printf("VIR "); break;
		case APAR: printf("APAR "); break;
		case FPAR: printf("FPAR "); break;
		case ACOL: printf("ACOL "); break;
		case FCOL: printf("FCOL "); break;
		case AKEY: printf("AKEY "); break;
		case FKEY: printf("FKEY "); break;
		case ID: printf("ID "); break;
		case NUM: printf("NUM "); break;
		case NOMERR: printf("NOMERR "); break;
		case EOF: printf("EOF "); break;
		default: printf("? "); break;
	}
}

// Funcao que retorna o proximo token
int pegarToken(void){
	int primeiraVez = 1;
	int tokenAtual;
	if (primeiraVez){
		primeiraVez = 0;
		//contLinha++; 
	}

	// Inicializa pilha de ID
	/*for(int i = 0; i < 5; i++){
		for(int j = 0; j < MAXLEXEMA; j++){
			pilha[i][j]=0;
		}
	}
	*/

	tokenAtual = yylex();
	strcpy(tokenString, yytext);
	/* imprimirToken(tokenAtual); */

	return tokenAtual;
}