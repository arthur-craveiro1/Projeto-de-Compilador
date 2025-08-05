// Arquivo para os tipos globais de variáveis

#ifndef GLOBAL_H
#define GLOBAL_H 1

#define MAXLEXEMA 21 // Tamanho maximo do lexema
#include<stdio.h>
char tokenString[40];
//int contErros = 0;

extern int indPilha; // Indice da pilha de lexemas
extern int contLinha; // Contador de linhas
extern int contErros;
extern char erros[100][100];
extern char* yytext; // Texto do lexema
extern char pilha[4][MAXLEXEMA]; // Pilha de lexemas
//extern FILE * arquivoEntrada;
//extern FILE * copiaArquivo; // Copia do arquivo de entrada
//extern FILE * arquivoSaida;

typedef enum{
    // depois especificar/enumerar erros de acordo com os slides
    DeclVoidVar, // Variavel declarada como void                          ERRO TIPO 3
    DeclFuncExiste, // Funcao declarada mais de uma vez                   ERRO TIPO 4 
    DeclVarExiste, //                                                     ERRO TIPO 4
    DeclFuncVar, // Funcao declarada com o mesmo nome de uma variavel     ERRO TIPO 7
    DeclVarFunc, // Variavel declarada com o mesmo nome de uma funcao     ERRO TIPO 7
    VarNaoDeclarada, //                                                   ERRO TIPO 1
    FuncaoNaoDeclarada, //                                                ERRO TIPO 5
    AtribFuncVoid, // Funcao do tipo void atribuida como variavel         ERRO TIPO 2
    FuncMainNaoDeclarada, //                                              ERRO TIPO 6
    VetorNaoDeclarado, //                                                 ERRO TIPO 1
    ChamadaFuncao // Funcao para ser chamada, mas falta ()                ERRO TIPO 7
} erroSemantico;

typedef enum{
    DECLARACAO, EXPRESSAO, NENHUM
} tipoNo;
/* Usade na tabela de simbolos */
typedef enum{
    tipo_Int, tipo_Void
} tipoTipo;

typedef enum{
    IfK, WhileK, ReturnINT, 
    ReturnVOID, NuloDecl, VarDeclK, 
    VetDeclK, FunDeclK, VarParamK, 
    VetParamK, ParamVoid // Declaracao de funcao com parametro void
} tipoDECL;

typedef enum{
    // mudar nomes
    OpK, // Operando
    OpRel, // Operador Relacional
    ConstK, // Constante
    IdK, // Uso de variavel
    AtivK, // Chamada de funcao
    VetorK, // Uso de vetor
    AssignK, //Atribuicao
    NuloExp // Nulo
} tipoEXP;

// Arvore de Analise Sintatica

typedef struct NoArvore{
    int numLinha;
    tipoNo tipo;
    tipoDECL tipoDeclaracao;
    tipoEXP tipoExpressao;
    char indiceEscopo[MAXLEXEMA];
    char lexema[MAXLEXEMA];
    struct NoArvore * filho[3]; // Ponteiro p/ filhos 
    struct NoArvore * irmao; // Ponteiro p/ irmao
} NoArvore;

typedef NoArvore * PonteiroNo;

// Criacao de um no da arvore, possui os seguintes parametros
PonteiroNo criaNo(char lexema[MAXLEXEMA], int numLinha, tipoNo tipoNo, tipoDECL tipoDeclaracao, tipoEXP tipoExpressao);

// Adicionar um novo filho
PonteiroNo adicionaFilho(PonteiroNo raiz, PonteiroNo no);

// Adicionar um novo irmao
PonteiroNo adicionaIrmao(PonteiroNo raiz, PonteiroNo no);

// Criacao de um no na arvore, com valores default - sem valores
PonteiroNo novoNo();

// Impressao da arvore
void imprimeArvore(PonteiroNo raiz, int num, FILE* arquivoResultado);

// Desaloca a arvore 
void desalocaArvore(PonteiroNo raiz);

// Funcao yylex adaptada para o parser 
int pegarToken(void);

// Funcao yyparse adaptada para a main
PonteiroNo parse(void);

#endif
