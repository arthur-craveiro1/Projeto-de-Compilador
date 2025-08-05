/* Arquivo que agrupa todos os elementos os quais compoem o Compilador */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "tabelaSimbolos.h"
#include "sintatico.tab.h"
#include "global.h"
#include "semantico.h"
#include "codInterm.h"
#include "codAssembly.h"
#include "codBinario.h"

void desaloca_estruturas_analise(PonteiroNo arvoreSintatia, PonteiroItem* tabelaHash);

extern void abrirArq(const char *nomeArquivo);

int main(int argc, char *argv[]){

    printf("Analises em execucao...\n");
    abrirArq(argv[1]);

    FILE* arquivoResultado = fopen("Resultados/arvoreSintatica.txt", "w+");

    if(arquivoResultado == NULL){
        printf("Erro ao criar arquivo de resultados!\n");
        return 1;
    }

    PonteiroNo arvoreSintatica = parse();

    if (contErros > 0) {
        printf("\nERROS LEXICOS:\n");
        for (int i = 0; i < contErros; i++) {
            printf("%s\n", erros[i]);
        }
    }

    // Verifica se a Arvore Sintatica foi criada corretamente
    if(arvoreSintatica == NULL){
        printf("\nNao foi possivel realizar a Analise Semantica\n");
        printf("\nExistem erros lexicos ou sintaticos no codigo\n");

        return 0;
    }
    //FIM DO ESPACO PARA TESTAR O CODIGO INTERMEDIARIO
    // Inicializa a Tabela de Simbolos
    PonteiroItem* tabelaHash = inicializaTabela();

    // Adiciona as funcoes input e output na tabela de simbolos
    insereTabela(tabelaHash, FunDeclK, tipo_Int, "input", "global", 0);
    insereTabela(tabelaHash, FunDeclK, tipo_Void, "output", "global", 0);

    PonteiroNo temp = arvoreSintatica;

    // Percorre a Arvore Sintatica e adiciona os itens de declaracao na Tabela
    percorreArvore(arvoreSintatica, tabelaHash, "global");

    // Verifica se a funcao main foi declarada
    if(procuraTabelaExp(tabelaHash, "main", "global", AtivK) == NULL){
        imprimeErroSemantico(FuncMainNaoDeclarada, "main", 0);
    }
    
    percorreLinhasArvore(tabelaHash, temp);
    imprimeArvore(arvoreSintatica, 0, arquivoResultado); // Imprime a Arvore Sintatica
    fclose(arquivoResultado);
    printf("\n\n");
    imprimeTabela(tabelaHash); // Imprime a Tabela de Simbolos

    if(ocorreuErroSemantico != 0){
        if(ocorreuErroSemantico == 1){
            printf("Codigo fonte possui %d erro semantico\n", ocorreuErroSemantico);
        }
        else{
            printf("Codigo fonte possui %d erros semanticos\n", ocorreuErroSemantico);
        }

        desaloca_estruturas_analise(arvoreSintatica, tabelaHash);

        return 0;
    }
    printf("Fase de Analise concluida com sucesso!\n");
    //ESPACO PARA TESTAR O CODIGO INTERMEDIARIO
    QuadLista * codIntermediario = criaCodIntermed(arvoreSintatica, tabelaHash);
    if(codIntermediario == NULL){
        printf("Erro ao gerar o codigo intermediario!\n");
        desaloca_estruturas_analise(arvoreSintatica, tabelaHash);
        return 1;
    }

    listaInst* listaAssembly = criaCodAssembly(codIntermediario);
    geraCodBinario(listaAssembly);
    // Caso tenha algum Erro Semantico

    //printf("Analises realizadas com sucesso!\n");

    return 0;
}

void desaloca_estruturas_analise(PonteiroNo arvoreSintatica, PonteiroItem* tabelaHash){
    desalocaArvore(arvoreSintatica);
    liberaTabela(tabelaHash);
    liberaListaQuadruplas();
}
