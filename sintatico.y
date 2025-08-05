%{

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "global.h"

#define YYSTYPE PonteiroNo
#define MAX_NOS 1000

int indPilha; // Indice da pilha de lexemas
char pilha[4][MAXLEXEMA]; // Pilha de lexemas

static int yylex(void);
void yyerror(char* s);
int yyparse(void);

char auxNome[MAXLEXEMA];
char id[MAXLEXEMA];
int auxErro;

// No raiz da Arvore Sintatica

PonteiroNo arvoreSintatica;

void imprimeArvore(PonteiroNo raiz, int num, FILE* arquivoResultado);
int pegarToken(void); 
PonteiroNo parse(void);

char auxLexema[MAXLEXEMA];
PonteiroNo nos[MAX_NOS];
int qtdNos = 0;

// funcoes que talvez tire
void abrirArq();

//extern int contLinha;
//extern int contErros;
//extern char erros[100][100];

%}
// Tokens que serao usados durante a Analise Sintatica

// %start entrada

%expect 1

%token ELSE IF INT RETURN VOID WHILE SOMA SUB MULT DIV MENOR MAIOR MEOI MAOI IGUAL DIF ATRI
%token PVIR VIR APAR FPAR ACOL FCOL AKEY FKEY
%token ID NUM NOMERR ERRO

//%left SOMA SUB
//%left MULT DIV 
//%nonassoc MENOR MAIOR MEOI MAOI IGUAL DIF

%%

//entrada:
    //| entrada programa
   // ;

programa: 
    declaracao_lista {
        arvoreSintatica = $1;
    }
    ;

declaracao_lista:
    declaracao_lista declaracao {
        if($1 != NULL){
            $$ = $1;
            adicionaIrmao($$, $2);
        }
        else{
            $$ = $2;
        }
    } 
    | declaracao {$$ = $1;}
    ;

declaracao:
    var_declaracao {$$ = $1;}
    | fun_declaracao {$$ = $1;}
    ;

var_declaracao:
    tipo_especificador ID PVIR {
        $$ = $1;
        $$->tipo = DECLARACAO;
        $$->tipoDeclaracao = VarDeclK;
        $$->numLinha = contLinha;

        PonteiroNo aux = novoNo();

        // debug
        //printf("ESTOU PRINTANDO O PILHA[INDPILHA AQUI]: %s\n", pilha[indPilha]);
        strcpy(aux->lexema, pilha[indPilha]);
        indPilha--;

        // para arrumar
        aux->numLinha = contLinha;
        adicionaFilho($$, aux);

        nos[qtdNos] = aux;
        qtdNos++;

    }
    | tipo_especificador ID ACOL NUM FCOL PVIR {
        $$ = $1;
        $$->tipo = DECLARACAO;
        $$->tipoDeclaracao = VetDeclK;
        $$->numLinha = contLinha;

        PonteiroNo aux = novoNo();
        PonteiroNo aux2 = novoNo();

        //aux eh o tamanho do vetor
        strcpy(aux->lexema, pilha[indPilha]);
        

        indPilha--;
        
        nos[qtdNos] = aux;
        qtdNos++;

        //aux2 eh o nome do vetor
        strcpy(aux2->lexema, pilha[indPilha]);
        indPilha--;

        aux2->numLinha = contLinha;
        //filho 0 eh o nome do vetor
        adicionaFilho($$, aux2);

        //filho 1 eh o tamanho do vetor
        aux->numLinha = contLinha;
        aux->tipo = EXPRESSAO;
        aux->tipoExpressao = ConstK;
        adicionaFilho($$, aux);

        nos[qtdNos] = aux2;
        qtdNos++;
    }
    | error { yyerror;}
    ;

tipo_especificador:
    INT {
        $$ = novoNo();
        $$->tipo = NENHUM;
        $$->tipoDeclaracao = NuloDecl;
        $$->tipoExpressao = NuloExp;
        $$->numLinha = contLinha;
        strcpy($$->lexema, "INT");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    | VOID {
        $$ = novoNo();
        strcpy($$->lexema, "VOID");
        $$->numLinha = contLinha;

        nos[qtdNos] = $$;
        qtdNos++;
    } 
    ;

// ID substituido por fun_id
fun_declaracao:
    tipo_especificador fun_id APAR params FPAR composto_decl{
        $$ = $1;

        adicionaFilho($$, $4);
        adicionaFilho($$, $2);
        adicionaFilho($2, $6);

        $$->tipo = DECLARACAO;
        $$->tipoDeclaracao = FunDeclK;
    }
    ;

fun_id:
    ID {
        $$ = novoNo();

        strcpy($$->lexema, pilha[indPilha]);
        indPilha--;

        $$->numLinha = contLinha;

        nos[qtdNos] = $$;
        qtdNos++;
    }
    ;

params: 
    param_lista {$$ = $1;}
    | VOID {
        $$ = novoNo();
        $$->tipo = DECLARACAO;
        $$->numLinha = contLinha;
        $$->tipoDeclaracao = ParamVoid;
        strcpy($$->lexema, "VOID");

        nos[qtdNos] == $$;
        qtdNos++;
    }
    ;

param_lista: 
    param_lista VIR param {
        if($1 != NULL){
            $$ = $1;
            adicionaIrmao($$, $3);
        }
        else{
            $$ = $3;
        }
    }
    | param {$$ = $1;}
    ;

param:
    tipo_especificador ID {
        $$ = $1;
        $$->tipo = DECLARACAO;
        $$->numLinha = contLinha;
        $$->tipoDeclaracao = VarParamK;

        PonteiroNo aux = novoNo();

        strcpy(aux->lexema, pilha[indPilha]);
        indPilha--;

        // para arrumar
        aux->numLinha = contLinha;

        adicionaFilho($$, aux);

        nos[qtdNos] = aux;
        qtdNos++;
    }
    | tipo_especificador ID ACOL FCOL {
        $$ = $1;
        $$->tipo = DECLARACAO;
        $$->numLinha = contLinha;
        $$->tipoDeclaracao = VetParamK;

        PonteiroNo aux = novoNo();

        strcpy(aux->lexema, pilha[indPilha]);
        indPilha--;

        // para arrumar
        aux->numLinha = contLinha;

        adicionaFilho($$, aux);

        nos[qtdNos] = aux;
        qtdNos++;
    }
    ;

composto_decl:
    AKEY local_declaracoes statement_lista FKEY {
        if($2 != NULL){
            $$ = $2;
            adicionaIrmao($$, $3);
        }
        else{
            $$ = $3;
        }
    }
    ;

local_declaracoes:
    local_declaracoes var_declaracao {
        if($1 != NULL){
            $$ = $1;
            adicionaIrmao($$, $2);
        }
        else{
            $$ = $2;
        }
    }
    | {$$ = NULL;}
    ;

statement_lista:
    statement_lista statement {
        if($1 != NULL){
            $$ = $1;
            adicionaIrmao($$, $2);
        }
        else{
            $$ = $2;
        }
    }
    | {$$ = NULL;}
    ;

statement:
    expressao_decl {$$ = $1;}
    | composto_decl {$$ = $1;}
    | selecao_decl {$$ = $1;}
    | iteracao_decl {$$ = $1;}
    | retorno_decl {$$ = $1;}
    ;

expressao_decl:
    expressao PVIR {$$ = $1;}
    | PVIR {$$ = NULL;}
    ;

// Regra fatoracao adicionada e regra selecao_decl alterada
selecao_decl:
    IF APAR expressao FPAR statement fatoracao {
        $$ = novoNo();
        strcpy($$->lexema, "IF");
        $$->tipo = DECLARACAO;
        $$->numLinha = contLinha;
        $$->tipoDeclaracao = IfK;

        adicionaFilho($$, $3);
        adicionaFilho($$, $5);
        if($6 != NULL){
            adicionaFilho($$, $6);
        }

        nos[qtdNos] = $$;
        qtdNos++;
    }
    ;

fatoracao: 
    ELSE statement {$$ = $2;}
    | {$$ = NULL;}
    ;


iteracao_decl:
    WHILE APAR expressao FPAR statement {
        $$ = novoNo();
        strcpy($$->lexema, "WHILE");
        $$->tipo = DECLARACAO;
        $$->numLinha = contLinha;
        $$->tipoDeclaracao = WhileK;

        adicionaFilho($$, $3);
        adicionaFilho($$, $5);

        nos[qtdNos] = $$;
        qtdNos++;
    }
    ;

retorno_decl:
    RETURN PVIR {
        $$ = novoNo();
        $$->tipo = DECLARACAO;
        $$->numLinha = contLinha;
        $$->tipoDeclaracao = ReturnVOID;
        strcpy($$->lexema, "ReturnVOID");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    | RETURN expressao PVIR{
        $$ = novoNo();
        $$->tipo = DECLARACAO;
        $$->numLinha = contLinha;
        $$->tipoDeclaracao = ReturnINT;
        strcpy($$->lexema, "ReturnINT");

        adicionaFilho($$, $2);
        
        nos[qtdNos] = $$;
        qtdNos++;
    }
    ;

expressao:
    var ATRI expressao {
        $$ = novoNo();
        strcpy($$->lexema, "=");
        $$->tipo = EXPRESSAO;
        $$->numLinha = contLinha;
        $$->tipoExpressao = AssignK;

        adicionaFilho($$, $1);
        adicionaFilho($$, $3);
        
        nos[qtdNos] = $$;
        qtdNos++;
    }
    | simples_expressao {$$ = $1;}
    ;

var:
    ID {
        $$ = novoNo();
        $$->tipo = EXPRESSAO;
        $$->numLinha = contLinha;
        $$->tipoExpressao = IdK;

        strcpy($$->lexema, pilha[indPilha]);
        indPilha--;

        nos[qtdNos] = $$;
        qtdNos++;
    }
    | ID ACOL expressao FCOL {
        $$ = novoNo();
        $$->tipo = EXPRESSAO;
        $$->numLinha = contLinha;
        $$->tipoExpressao = VetorK;

        strcpy($$->lexema, pilha[indPilha]);
        indPilha--;

        // para arrumar
        $3->numLinha = contLinha;

        adicionaFilho($$, $3);

        nos[qtdNos] = $$;
        qtdNos++;
    }
    ;

simples_expressao:
    soma_expressao relacional soma_expressao {
        $$ = $2;
        $$->tipo = EXPRESSAO;
        $$->numLinha = contLinha;
        $$->tipoExpressao = OpRel;

        adicionaFilho($$, $1);
        adicionaFilho($$, $3);
    }
    | soma_expressao {$$ = $1;}
    ;

// Regra operador_relacional adicionada e regra relacional adaptada
relacional:
    operador_relacional{
        $$ = $1;
    }
    ;

operador_relacional:
    IGUAL{
        $$ = novoNo();
        strcpy($$->lexema, "IGUAL");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    | DIF {
        $$ = novoNo();
        strcpy($$->lexema, "DIF");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    | MENOR {
        $$ = novoNo();
        strcpy($$->lexema, "MENOR");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    | MAIOR {
        $$ = novoNo();
        strcpy($$->lexema, "MAIOR");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    | MEOI {
        $$ = novoNo();
        strcpy($$->lexema, "MEOI");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    | MAOI {
        $$ = novoNo();
        strcpy($$->lexema, "MAOI");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    ;

soma_expressao:
    soma_expressao soma termo {
        $$ = $2;
        $$->tipo = EXPRESSAO;
        $$->numLinha = contLinha;
        $$->tipoExpressao = OpK;

        adicionaFilho($$, $1);
        adicionaFilho($$, $3);
    }
    | termo {$$ = $1;}
    ;

soma:
    SOMA {
        $$ = novoNo();
        strcpy($$->lexema, "SOMA");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    | SUB {
        $$ = novoNo();
        strcpy($$->lexema, "SUB");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    ;

termo:
    termo mult fator {
        $$ = $2;
        $$->tipo = EXPRESSAO;
        $$->numLinha = contLinha;
        $$->tipoExpressao = OpK;

        adicionaFilho($$, $1);
        adicionaFilho($$, $3);
    }
    | fator {$$ = $1;}
    ;

mult:
    MULT {
        $$ = novoNo();
        strcpy($$->lexema, "MULT");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    | DIV {
        $$ = novoNo();
        strcpy($$->lexema, "DIV");

        nos[qtdNos] = $$;
        qtdNos++;
    }
    ;

fator:
    APAR expressao FPAR {$$ = $2;}
    | var {$$ = $1;}
    | ativacao {$$ = $1;}
    | NUM {
        $$ = novoNo();
        $$->tipo = EXPRESSAO;
        $$->numLinha = contLinha;
        $$->tipoExpressao = ConstK;

        strcpy($$->lexema, pilha[indPilha]);
        indPilha--;

        nos[qtdNos] == $$;
        qtdNos++;
    }
    ;

// Regra ativacao alterada
ativacao:
    fun_id APAR args FPAR {
        $$ = $1;
        $$->tipo = EXPRESSAO;
        $$->numLinha = contLinha;
        $$->tipoExpressao = AtivK;
        adicionaFilho($$, $3);
    }
    ;

args:
    arg_lista {$$ = $1;}
    | {$$ = NULL;}
    ;

arg_lista:
    arg_lista VIR expressao {
        if($1 != NULL){
            $$ = $1;
            adicionaIrmao($$, $3);
        } else $$ = $3;
    }
    | expressao {
        $$ = $1;
    }
    ;

%%

// Funcao para erros sintaticos
void yyerror (char *s){
    printf("\n Erro Sintatico na linha: %d", contLinha);

    switch(auxErro){
        case NUM:
        printf(": '%s' nao era esperado (NUM)", yytext);
        break;

        case SOMA:
        printf(": '%s' nao era esperado (SOMA)", yytext);
        break;

        case SUB:
        printf(": '%s' nao era esperado (SUB)", yytext);
        break;

        case MULT:
        printf(": '%s' nao era esperado (MULT)", yytext);
        break;

        case DIV:
        printf(": '%s' nao era esperado (DIV)", yytext);
        break;

        case INT:
        printf(": '%s' nao era esperado (INT)", yytext);
        break;

        case ID:
        printf(": '%s' nao era esperado (ID)", yytext);
        break;

        case VOID:
        printf(": '%s' nao era esperado (VOID)", yytext);
        break;

        case WHILE:
        printf(": '%s' nao era esperado (WHILE)", yytext);
        break;

        case ELSE:
        printf(": '%s' nao era esperado (ELSE)", yytext);
        break;

        case IF:
        printf(": '%s' nao era esperado (IF)", yytext);
        break;

        case APAR:
        printf(": '%s' nao era esperado (APAR)", yytext);
        break;

        case FPAR:
        printf(": '%s' nao era esperado (FPAR)", yytext);
        break;

        case RETURN:
        printf(": '%s' nao era esperado (RETURN)", yytext);
        break;

        case VIR:
        printf(": '%s' nao era esperado (VIR)", yytext);
        break;

        case AKEY:
        printf(": '%s' nao era esperado (AKEY)", yytext);
        break;

        case FKEY:
        printf(": '%s' nao era esperado (FKEY)", yytext);
        break;

        case PVIR:
        printf(": '%s' nao era esperado (PVIR)", yytext);
        break;

        case ATRI:
        printf(": '%s' nao era esperado (ATRI)", yytext);
        break;

        case ACOL:
        printf(": '%s' nao era esperado (ACOL)", yytext);
        break;

        case FCOL:
        printf(": '%s' nao era esperado (FCOL)", yytext);
        break;

        case IGUAL:
        printf(": '%s' nao era esperado (IGUAL)", yytext);
        break;

        case DIF:
        printf(": '%s' nao era esperado (DIF)", yytext);
        break;

        case MENOR:
        printf(": '%s' nao era esperado (MENOR)", yytext);
        break;

        case MEOI:
        printf(": '%s' nao era esperado (MEOI)", yytext);
        break;

        case MAIOR:
        printf(": '%s' nao era esperado (MAIOR)", yytext);
        break;

        case MAOI:
        printf(": '%s' nao era esperado (MAOI)", yytext);
        break;

        case ERRO:
        printf(": '%s' nao era esperado (ERRO)", yytext);
        break;
    }
    printf("\n");

    // Desaloca os nos ate esse ponto
    for(int i = 0; i < qtdNos; i++){
        free(nos[i]);
    }
    arvoreSintatica = NULL;
}

int yylex(void){
    return (auxErro = pegarToken());
}

PonteiroNo parse(void){
    yyparse();
    return arvoreSintatica;
}