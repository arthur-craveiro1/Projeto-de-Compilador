#include "codAssembly.h"
#include "codInterm.h"
#include "global.h"
#include <stdio.h>
/* Puxar as quádruplas do arquivo de coiso*/

noInstrucoes *inicioCodAssembly = NULL; /* Lista de instruções de assembly */


const char * stringInstrucoesAssembly[] = {
    "add", "addi", "sub", "subi", "mult", "div", "and", "or", "andi", "ori", 
    "nor", "xnor", "loadI", "load", "store", "inst_X", "inst_Y",
    "move", "halt", "nops", "beq", "bne", "bgt", "bge", 
    "blt", "ble", "jump", "jumpreg", "jal",
    "in", "out"
};

const char * stringRegistradores[] = {
    "$zero", "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", 
    "$t7", "$t8", "$t9", "$t10", "$t11", "$t12", "$t13", 
    "$t14", "$t15", "$t16", "$t17", "$t18", "$t19", 
    "$t20", "$t21", "$t22", "$t23", "$t24", 
    "$t25", "$gp", "$ret", "$fp", 
    "$sp", "$ra"
};

/* Inicializar as listas */
// noVar *listaVariaveis = NULL;
listaInst *listaInstrucoes = NULL;
noLabel *listaLabels = NULL;
noLabel * listaLabelsFuncoes = NULL; /* Lista de labels de funcoes */
listaEscopo *listaEscopos = NULL;
parametro *listaParam = NULL;
/* Cada escopo inicializado possui sua própria lista de variáveis, prevenindo assim memory leaks */
int frameInicio = 2; /* Posicao a partir de onde inicia as declarações de variaveis dentro de um frame */ 
int nLinhaAssembly = 1; /* Contador de linhas */
int topoPilhaParam = 0; /* Topo da pilha de parametros */

static inline bool is_temp_register(const char *str) {
    return strncmp(str, "$t_", 3) == 0;
}

int getNumLabel(char * nomeLabel){
    char * lblLabel;
    lblLabel = (char*) malloc(strlen(nomeLabel)* sizeof(char));
    strcpy(lblLabel, nomeLabel);

    lblLabel[0]= '0';
    lblLabel[1]= '0';

    return atoi(lblLabel);    
}

registradores getNumReg(char * reg){
    char * lblReg;
    lblReg = (char*) malloc(strlen(reg)* sizeof(char));
    strcpy(lblReg, reg);

    lblReg[0]= '0';
    lblReg[1]= '0';
    lblReg[2]= '0';
    int numReg = atoi(lblReg);
    if(numReg<=26)
        return numReg+1;
    else return numReg;    
}


listaInst* criaCodAssembly(QuadLista *inicioQuadruplas){
    QuadLista *aux = inicioQuadruplas;
    int offset, caseBranch;
    /* Colocar o insere nops aqui só pra atualizar o clock */
    insereTipo4(inst_nops, 0);
    insereTipo4(inst_nops, 0);
    
    while(aux != NULL){
        switch(aux->op){
            case add:{
                insereTipo1(inst_add, getNumReg(aux->end1.conteudo.nome),
                                    getNumReg(aux->end2.conteudo.nome), 
                                    getNumReg(aux->end3.conteudo.nome));}
            break;

            case sub:{
                insereTipo1(inst_sub, getNumReg(aux->end1.conteudo.nome),
                                    getNumReg(aux->end2.conteudo.nome), 
                                    getNumReg(aux->end3.conteudo.nome));}
            break;

            case mult:{
                insereTipo1(inst_mult, getNumReg(aux->end1.conteudo.nome),
                                    getNumReg(aux->end2.conteudo.nome), 
                                    getNumReg(aux->end3.conteudo.nome));}
            break;
            
            case div1:{
                insereTipo1(inst_div, getNumReg(aux->end1.conteudo.nome),
                                    getNumReg(aux->end2.conteudo.nome), 
                                    getNumReg(aux->end3.conteudo.nome));}
            break;

            case alocaMemVar:{
                insereVar(aux->end1.conteudo.nome, aux->end2.conteudo.nome);
                if(strcmp(aux->end1.conteudo.nome, "global") != 0)
                    insereTipo2(inst_addi, $topoPRegs, $topoPRegs, 1);}
            break;

            case alocaMemVet:{
                insereVet(aux->end1.conteudo.nome, aux->end2.conteudo.nome, aux->end3.conteudo.val);
                if(strcmp(aux->end1.conteudo.nome, "global") != 0){ //se for global, o enderecamento ocorre diretamente na memoria
                    insereTipo2(inst_store, $topoPRegs, $topoPRegs, 1);     //salva o ENDERECO do vetor na sua primeira linha
                    if(aux->end3.conteudo.val < 0){
                        insereTipo2(inst_addi, $topoPRegs, $topoPRegs, 1);
                    }
                    else{
                        insereTipo2(inst_addi, $topoPRegs, $topoPRegs, aux->end3.conteudo.val+1);}
                    }
                }
              
            break;
            
            case loadVar: {
                /* Primeiro precisamos saber se o loadVar é load ou loadImediato, para isso vamos olhar o coiso do end1 */
                if(aux->end1.tipo == String){
                    offset = getMemLoc(aux->end1.conteudo.nome, aux->end3.conteudo.nome);
                    if(strcmp(aux->end1.conteudo.nome, "global") != 0){
                        insereTipo2(inst_load, getNumReg(aux->end2.conteudo.nome), 
                                            $ptrFrame, 
                                            offset);
                    }
                    else{
                        insereTipo2(inst_load, getNumReg(aux->end2.conteudo.nome), $zero, offset);
                    }
                }
                else if(aux->end1.tipo == Vazio){
                    insereTipo3(inst_loadImediato, getNumReg(aux->end2.conteudo.nome), 
                                        aux->end3.conteudo.val);
                }}
            break;
            
            case store:
                /* Precisamos pegar memLoc(offset) da variavel, */
                //dois casos, e2 pode ser registrador OU pode ser variavel
                if(is_temp_register(aux->end2.conteudo.nome)){
                    //caso de e2 ser registrador
                    insereTipo2(inst_store, getNumReg(aux->end2.conteudo.nome),
                                    getNumReg(aux->end3.conteudo.nome), 0);
                } else{ 
                //caso de e2 ser uma variavel
                // printf("Variavel %s\n", aux->end3.conteudo.nome);
                // printf("GetNumReg: %d\n", getNumReg(aux->end3.conteudo.nome));
                offset = getMemLoc(aux->end1.conteudo.nome, aux->end2.conteudo.nome);
                if(strcmp(aux->end1.conteudo.nome, "global") != 0){
                    insereTipo2(inst_store, $ptrFrame, 
                                            getNumReg(aux->end3.conteudo.nome),
                                        offset);}
                else{
                    insereTipo2(inst_store, $zero, getNumReg(aux->end3.conteudo.nome), offset);
                }
            }
            break;

            case move:{ /* Não usamos a partir do compilador, só em inst diretas do processador */
            /* Adaptamos a existência do move para um addi */
            /* Formato do move no codigo intermediario eh escopo, rd, rs*/
                insereTipo2(inst_addi, $ret, getNumReg(aux->end2.conteudo.nome), 0);}
            break;

            case seq:{
                /* Vale lembrarrrr estamos fazendo ao contrário, 
                daí temos que inverter a operação e a ordem dos registradores*/
                caseBranch = b_seq;
                insereTipo2(inst_bne, getNumReg(aux->end2.conteudo.nome), 
                                        getNumReg(aux->end3.conteudo.nome), 
                                        getNumLabel(aux->prox->end2.conteudo.nome));}
            break;

            case sne:{
                /* Vale lembrarrrr estamos fazendo ao contrário, 
                daí temos que inverter a operação e a ordem dos registradores*/
                caseBranch = b_sne;
                insereTipo2(inst_beq, getNumReg(aux->end2.conteudo.nome), 
                                        getNumReg(aux->end3.conteudo.nome), 
                                        getNumLabel(aux->prox->end2.conteudo.nome));}
            break;
            
            case sgt:{
                /* Vale lembrarrrr estamos fazendo ao contrário, 
                daí temos que inverter a operação e a ordem dos registradores*/
                caseBranch = b_sgt;
                insereTipo2(inst_ble, getNumReg(aux->end2.conteudo.nome), 
                                        getNumReg(aux->end3.conteudo.nome), 
                                        getNumLabel(aux->prox->end2.conteudo.nome));}
            break; 

            case sge:{
                /* Vale lembrarrrr estamos fazendo ao contrário, 
                daí temos que inverter a operação e a ordem dos registradores*/
                caseBranch = b_sge;
                insereTipo2(inst_blt, getNumReg(aux->end2.conteudo.nome), 
                                        getNumReg(aux->end3.conteudo.nome), 
                                        getNumLabel(aux->prox->end2.conteudo.nome));}
            break;
            
            case slt:{
                /* Vale lembrarrrr estamos fazendo ao contrário, 
                daí temos que inverter a operação e a ordem dos registradores*/
                caseBranch = b_slt;
                insereTipo2(inst_bge, getNumReg(aux->end2.conteudo.nome), 
                                        getNumReg(aux->end3.conteudo.nome), 
                                        getNumLabel(aux->prox->end2.conteudo.nome));}
            break;
            
            case sle:{
                /* Vale lembrarrrr estamos fazendo ao contrário, 
                daí temos que inverter a operação e a ordem dos registradores*/
                caseBranch = b_sle;
                insereTipo2(inst_bgt, getNumReg(aux->end2.conteudo.nome), 
                                        getNumReg(aux->end3.conteudo.nome), 
                                        getNumLabel(aux->prox->end2.conteudo.nome));}
            break; 

            case IfFalse:
            /* Tratamos ao longo dos cases dos branches */
            break;
            
            case label_op:
                criaLabel(aux->end1.conteudo.nome);
            break;

            case param:
                // transfere o valor do registrador que foi passado para o registrador reservado para chamadas de funcao
                // insereTipo2(inst_addi, (registradores) topoPilhaParam +18, 
                                // getNumReg(aux->end1.conteudo.nome), 0);
                insereParam(getNumReg(aux->end1.conteudo.nome));
            break;
            
            case stack:   
                //salva os registradores que serão usados na função para depois recuperar o contexto
                insereTipo2(inst_store, $topoPRegs, (registradores) (aux->end1.conteudo.val +1), 0);
                insereTipo2(inst_addi, $topoPRegs, $topoPRegs, 1);
            break;
            
            case pop:
                /* Desempilha o parametro da pilha de parametros */
                // popParam(aux->end1.conteudo.val + 1);
                insereTipo2(inst_subi, $topoPRegs, $topoPRegs, 1);
            break;
            
            case call:
                if(strcmp(aux->end1.conteudo.nome, "input")==0){
                    insereTipo3(inst_in, $ret, 0);
                }
                else if(strcmp(aux->end1.conteudo.nome, "output")==0){
                    insereTipo3(inst_out, listaParam->endReg, 0);
                    popParam();
                }
                else{
                    //inicializa o frame pointer da main
                    /* */
                    insereTipo2(inst_store, $topoPRegs ,$ptrFrame,  0); 
                    insereTipo2(inst_addi, $ptrFrame, $topoPRegs, 0);
                    insereTipo2(inst_addi, $topoPRegs, $topoPRegs, 1);
                    
                    // passa o topo da pilha para o frame pointer
                    // insereTipo3(inst_loadImediato, $pcAux, nLinhaAssembly); //salva o numero da linha em um registrador
                    // insereTipo2(inst_store, $topoPRegs, $pcAux, 0);         //salva no topo da pilha o valor da linha pra voltar depois
                    // insereTipo2(inst_addi, $topoPRegs, $topoPRegs, 1);      

                    int qtdParam = aux->end2.conteudo.val; //quantidade de parametros
                    for(int i = qtdParam+frameInicio-1; i >= frameInicio; i--){
                        insereTipo2(inst_store, $ptrFrame, listaParam->endReg, i);
                        popParam();
                    }
                    int linha = getLinhaFunc(aux->end1.conteudo.nome);
                    insereTipo3(inst_jal, $pcAux, linha);
                    insereTipo2(inst_addi, $topoPRegs, $ptrFrame, 0); //reseta o frame pointer
                    insereTipo2(inst_load, $ptrFrame, $ptrFrame, 0);
                }
            break;
                
            case funInicio:{
                insereFuncNome(aux->end1.conteudo.nome);
                // criaLabel(aux);
                if(strcmp(aux->end1.conteudo.nome, "main") != 0){
                    insereTipo2(inst_store, $ptrFrame, $pcAux, 1);
                    insereTipo2(inst_addi, $topoPRegs, $topoPRegs, 1);
                }}
            break;
            
            case funFim:{
                //printf("Função %s finalizada\n", aux->end1.conteudo.nome);
                if(strcmp(aux->end1.conteudo.nome, "main")!=0){
                    insereTipo2(inst_load, $pcAux, $ptrFrame, 1);
                    insereTipo2(inst_jumpreg, $pcAux, $zero, $zero);
                }}
            break;

            case loadVet:
                //instrucao destino enderecoBase indice(offset) (NO ASSEMBLY)
                //instrucao destino dado (NO INTERMEDIARIO)
                //Precisamos de um addi antes pq nosso offset do assembly so aceita numeros, e nao registradores
                insereTipo2(inst_load, getNumReg(aux->end1.conteudo.nome), getNumReg(aux->end2.conteudo.nome), 0);
            break;

            case jump:
                insereTipo4(inst_jump, getNumLabel(aux->end1.conteudo.nome));
                break;

            default: break;

        }
        aux = aux->prox;
    }
    /* Agora vamos inserir os labels */
    matching(listaInstrucoes->inicio);
    insereTipo4(inst_halt, 0); // Coloca o halt no final do código
    insereJumpMain();
    imprimeCodAssembly();
    return listaInstrucoes;
}


void insereJumpMain(){
    noInstrucoes* aux = listaInstrucoes->inicio;
    
    while(aux->prox->inst == inst_nops){
        //printf("Instrucao: %d \n", aux->inst);
        aux = aux->prox;
    }
    int linha = getLinhaFunc("main");
    noInstrucoes* novo = (noInstrucoes*) malloc(sizeof(noInstrucoes));
    novo->inst = inst_jump;
    novo->valRegs.imediato = linha;
    novo->tipoInst = 4;
    novo->prox = aux->prox;
    aux->prox = novo;

}

int getMemLoc(char* escopo, char* nome){
    /* Percorre primeiro a lista de escopos e depois busca a variável na lista */
    noEscopo * aux = listaEscopos->inicio;
    while(aux != NULL){
        if(strcmp(aux->nome, escopo) == 0 || strcmp(aux->nome, "global") == 0){
            noVar * auxVar = aux->listaVar;
            while(auxVar != NULL){
                if(strcmp(auxVar->nome, nome) == 0){
                    return auxVar->memLoc;
                }
                auxVar = auxVar->prox;
            }
        }
        aux = aux->prox;
    }/* OLHAR AQUI TAMBÉM */
    printf("Erro: Variavel %s nao encontrada no escopo %s\n", nome, escopo);
    return -1;
}

void insereVet(char * escopo, char * nome, int tamanho){
    if(listaEscopos== NULL){
        listaEscopos = (listaEscopo *) malloc(sizeof(listaEscopo));
        if (listaEscopos == NULL) {
            fprintf(stderr, "Erro ao alocar memória para lista de escopos - Vetor.\n");
            return;
        }
        noEscopo* novo = (noEscopo *) malloc(sizeof(noEscopo));
        if((strcmp(escopo, "global")==0) || (strcmp(escopo, "main")==0) ){
            novo->posAtualMem = 0; // Inicia o frame global na posicao 2
        } 
        else{
            novo->posAtualMem = frameInicio;
        }
        // cria o no de escopo
        novo->nome = (char *) malloc(strlen(escopo) * sizeof(char));
        strcpy(novo->nome, escopo);
        novo->prox = NULL;
        /* Cria nó da variável */
        noVar * novaVar = (noVar *) malloc(sizeof(noVar));
        novaVar->memLoc = novo->posAtualMem;
        novo->posAtualMem = novo->posAtualMem + tamanho + 1; // aqui incrementa a posicao de memoria do escopo avisando que já tem uma variável
        novaVar->tipo = 1;
        novaVar->tamanho = tamanho;
        novaVar->nome = (char *) malloc(strlen(nome) * sizeof(char));
        strcpy(novaVar->nome, nome);
        novaVar->prox = NULL;
        novo->listaVar = novaVar;
        // printf("Criou escopo %s\n", novo->nome);
        /* Insere tudo na lista de escopo */
        listaEscopos->inicio = novo;
        listaEscopos->fim = novo;
    }
    else{/* Vamos percorrer a lista para ver se encontramos o escopo da variavel */
        noEscopo * aux = listaEscopos->inicio;
        bool escopoEncontrado = false;
        while(aux != NULL){ /* Verifica escopo */
            if(strcmp(aux->nome, escopo) == 0){
                escopoEncontrado = true; break;
            }
            aux = aux->prox;
        }
        if(escopoEncontrado){
            noVar * novaVar = (noVar *) malloc(sizeof(noVar));
            novaVar->memLoc = aux->posAtualMem;
            aux->posAtualMem = aux->posAtualMem + tamanho + 1; // aqui incrementa a posicao de memoria do escopo
            novaVar->tipo = 1;
            novaVar->tamanho = tamanho;
            novaVar->nome = (char *) malloc(strlen(nome) * sizeof(char));
            strcpy(novaVar->nome, nome);
            novaVar->prox = aux->listaVar; /* Insere no inicio da lista */
            aux->listaVar = novaVar; /* Insere a nova variavel na lista de variaveis do escopo */
        }
        else{
            /* Se não existe o escopo, cria  */
            noEscopo* novoEsc = (noEscopo *) malloc(sizeof(noEscopo));
            if((strcmp(escopo, "global")==0) || (strcmp(escopo, "main")==0) ){
                novoEsc->posAtualMem = 0; // Inicia o frame global na posicao 2
            } 
            else{
                novoEsc->posAtualMem = frameInicio;
            }/* Primeiro popula o escopo depois coloca na lista */
            novoEsc->nome = (char *) malloc(strlen(escopo) * sizeof(char));
            strcpy(novoEsc->nome, escopo);
            novoEsc->prox = NULL;
            /* Cria lista de variável */
            noVar * novaVar = (noVar *) malloc(sizeof(noVar));
            novaVar->memLoc = novoEsc->posAtualMem;
            novoEsc->posAtualMem = novoEsc->posAtualMem + 1 +  tamanho; // aqui incrementa a posicao de memoria do escopo
            novaVar->tipo = 1;
            novaVar->tamanho = tamanho;
            novaVar->nome = (char *) malloc(strlen(nome) * sizeof(char));
            strcpy(novaVar->nome, nome);
            novaVar->prox = NULL;
            /* Colocamos na lista de variaveis */
            novoEsc->listaVar = novaVar;
            /* Insere tudo na lista de escopos */
            listaEscopos->fim->prox = novoEsc; /* Insere no final da lista de escopos */
            listaEscopos->fim = novoEsc; /* Atualiza o fim da lista de escopos */
        }
    }
}
void insereVar(char *escopo, char *nome){
    /* Tratando os casos: 
        * Se não existe lista de escopos: inicializa primeiro e depois inicializa a lista de variáveis
        * Se existe uma lista de escopos e existe o escopo: coloca a nova variavel no inicio da lista 
        * Se existe lista de escopos mas não existe escopo: cria novo escopo e põe variável na lista (vazia) */
    // noVar* novo = (noVar*) malloc(sizeof(noVar));
    // novo->memLoc;
    if(listaEscopos== NULL){
        listaEscopos = (listaEscopo *) malloc(sizeof(listaEscopo));
        if (listaEscopos == NULL) {
            fprintf(stderr, "Erro ao alocar memória para lista de escopos - Variavel.\n");
            return;
        }
        noEscopo* novo = (noEscopo *) malloc(sizeof(noEscopo));
        if((strcmp(escopo, "global")==0) || (strcmp(escopo, "main")==0) ){
            novo->posAtualMem = 0; // Inicia o frame global na posicao 2
        } 
        else{
            novo->posAtualMem = frameInicio;
        }
        // cria o no de escopo
        novo->nome = (char *) malloc(strlen(escopo) * sizeof(char));
        strcpy(novo->nome, escopo);
        novo->prox = NULL;
        /* Cria nó da variável */
        noVar * novaVar = (noVar *) malloc(sizeof(noVar));
        novaVar->memLoc = novo->posAtualMem;
        novo->posAtualMem++; // aqui incrementa a posicao de memoria do escopo avisando que já tem uma variável
        novaVar->tipo = 0;
        novaVar->tamanho = -1;
        novaVar->nome = (char *) malloc(strlen(nome) * sizeof(char));
        strcpy(novaVar->nome, nome);
        novaVar->prox = NULL;
        novo->listaVar = novaVar;
        // printf("Criou escopo %s\n", novo->nome);
        /* Insere tudo na lista de escopo */
        listaEscopos->inicio = novo;
        listaEscopos->fim = novo;
    }
    else{/* Vamos percorrer a lista para ver se encontramos o escopo da variavel */
        noEscopo * aux = listaEscopos->inicio;
        bool escopoEncontrado = false;
        while(aux != NULL){ /* Verifica escopo */
            if(strcmp(aux->nome, escopo) == 0){
                escopoEncontrado = true; break;
            }
            aux = aux->prox;
        }
        if(escopoEncontrado){
            noVar * novaVar = (noVar *) malloc(sizeof(noVar));
            novaVar->memLoc = aux->posAtualMem;
            aux->posAtualMem++; // aqui incrementa a posicao de memoria do escopo
            novaVar->tipo = 0;
            novaVar->tamanho = -1;
            novaVar->nome = (char *) malloc(strlen(nome) * sizeof(char));
            strcpy(novaVar->nome, nome);
            novaVar->prox = aux->listaVar; /* Insere no inicio da lista */
            aux->listaVar = novaVar; /* Insere a nova variavel na lista de variaveis do escopo */
        }
        else{
            /* Se não existe o escopo, cria  */
            noEscopo* novoEsc = (noEscopo *) malloc(sizeof(noEscopo));
            if((strcmp(escopo, "global")==0) || (strcmp(escopo, "main")==0) ){
                novoEsc->posAtualMem = 0; // Inicia o frame global na posicao 2
            } 
            else{
                novoEsc->posAtualMem = frameInicio;
            }/* Primeiro popula o escopo depois coloca na lista */
            novoEsc->nome = (char *) malloc(strlen(escopo) * sizeof(char));
            strcpy(novoEsc->nome, escopo);
            novoEsc->prox = NULL;
            /* Cria lista de variável */
            noVar * novaVar = (noVar *) malloc(sizeof(noVar));
            novaVar->memLoc = novoEsc->posAtualMem;
            novoEsc->posAtualMem++; // aqui incrementa a posicao de memoria do escopo
            novaVar->tipo = 0;
            novaVar->tamanho = -1;
            novaVar->nome = (char *) malloc(strlen(nome) * sizeof(char));
            strcpy(novaVar->nome, nome);
            novaVar->prox = NULL;
            /* Colocamos na lista de variaveis */
            novoEsc->listaVar = novaVar;
            /* Insere tudo na lista de escopos */
            listaEscopos->fim->prox = novoEsc; /* Insere no final da lista de escopos */
            listaEscopos->fim = novoEsc; /* Atualiza o fim da lista de escopos */
        }
    }
}


void insereTipo1(instrucoesAssembly operacao, registradores rd, registradores rs, registradores rt){
    noInstrucoes * temp = (noInstrucoes *) malloc(sizeof(noInstrucoes));
    nLinhaAssembly++;
    if (temp == NULL) {
        fprintf(stderr, "Erro ao alocar memória para instrução.\n");
        return;
    }
    // printf("Inserindo instrucao %d\n", operacao);
    temp->inst = operacao;
    temp->rA = rd;
    temp->rB = rs;
    temp->rC = rt;
    temp->valRegs.endereco = NULL;  // ou "" se for string
    temp->tipoInst = 1;
    temp->prox = NULL;

    if (listaInstrucoes == NULL) {
        listaInstrucoes = (listaInst *) malloc(sizeof(listaInst));
        if (listaInstrucoes == NULL) {
            fprintf(stderr, "Erro ao alocar memória para lista de instruções.\n");
            free(temp);
            return;
        }
        listaInstrucoes->inicio = temp;
        listaInstrucoes->fim = temp;
    } else {
        listaInstrucoes->fim->prox = temp;
        listaInstrucoes->fim = temp;
    }
}

void insereTipo2(instrucoesAssembly operacao, registradores rd, registradores rs, int imed14){
    noInstrucoes * temp = (noInstrucoes *) malloc(sizeof(noInstrucoes));
    nLinhaAssembly++;
    if (temp == NULL) {
        fprintf(stderr, "Erro ao alocar memória para instrução.\n");
        return;
    }

    temp->inst = operacao;
    temp->rA = rd;
    temp->rB = rs;
    temp->rC = -1;
    temp->valRegs.imediato = imed14;  
    temp->tipoInst = 2;
    temp->prox = NULL;

    if (listaInstrucoes == NULL) {
        listaInstrucoes = (listaInst *) malloc(sizeof(listaInst));
        if (listaInstrucoes == NULL) {
            fprintf(stderr, "Erro ao alocar memória para lista de instruções.\n");
            free(temp);
            return;
        }
        listaInstrucoes->inicio = temp;
        listaInstrucoes->fim = temp;
    } else {
        listaInstrucoes->fim->prox = temp;
        listaInstrucoes->fim = temp;
    }
}

void insereTipo3(instrucoesAssembly operacao, registradores rs_rd, int imed20){
    /* Tipo 3    -> loadImediato e Jal
    loadImediato -> loadI rd IM20
    Jal -> Jal r*/
    nLinhaAssembly++;
    noInstrucoes * temp = (noInstrucoes *) malloc(sizeof(noInstrucoes));
    if (temp == NULL) {
        fprintf(stderr, "Erro ao alocar memória para instrução.\n");
        return;
    }

    temp->inst = operacao;
    temp->rA = rs_rd;
    temp->rB = -1; // Não utilizado
    temp->rC = -1; // Não utilizado
    temp->valRegs.imediato = imed20;  // ou "" se for string
    temp->tipoInst = 3;
    temp->prox = NULL;

    if (listaInstrucoes == NULL) {
        listaInstrucoes = (listaInst *) malloc(sizeof(listaInst));
        if (listaInstrucoes == NULL) {
            fprintf(stderr, "Erro ao alocar memória para lista de instruções.\n");
            free(temp);
            return;
        }
        listaInstrucoes->inicio = temp;
        listaInstrucoes->fim = temp;
    } else {
        listaInstrucoes->fim->prox = temp;
        listaInstrucoes->fim = temp;
    }
}


void insereTipo4(instrucoes operacao, int imed26){
    /* Tipo 4 -> Jump e JumpReg
    Jump -> jump IM26
    JumpReg -> jumpReg r*/
    nLinhaAssembly++;
    noInstrucoes * temp = (noInstrucoes *) malloc(sizeof(noInstrucoes));
    if (temp == NULL) {
        fprintf(stderr, "Erro ao alocar memória para instrução.\n");
        return;
    }

    temp->inst = operacao;
    temp->rA = -1; // Não utilizado
    temp->rB = -1; // Não utilizado
    temp->rC = -1; // Não utilizado
    temp->valRegs.imediato = imed26;  // ou "" se for string
    temp->tipoInst = 4;
    temp->prox = NULL;

    if (listaInstrucoes == NULL) {
        listaInstrucoes = (listaInst *) malloc(sizeof(listaInst));
        if (listaInstrucoes == NULL) {
            fprintf(stderr, "Erro ao alocar memória para lista de instruções.\n");
            free(temp);
            return;
        }
        listaInstrucoes->inicio = temp;
        listaInstrucoes->fim = temp;
    } else {
        listaInstrucoes->fim->prox = temp;
        listaInstrucoes->fim = temp;
    }
}

void imprimeCodAssembly(){
    noInstrucoes *aux = listaInstrucoes->inicio;
    if(aux == NULL) {
        printf("Lista de instruções vazia.\n");
        return;
    }

    FILE* arquivo = fopen("Resultados/codAssembly.txt", "w");
    if(arquivo == NULL){
        fprintf(stderr, "Erro ao abrir o arquivo codAssembly.txt\n");
        return;
    }

    while(aux != NULL){
        switch(aux->tipoInst){
            case 1:
                fprintf(arquivo, "%s %s %s %s\n",
                    stringInstrucoesAssembly[aux->inst],
                    stringRegistradores[aux->rA],
                    stringRegistradores[aux->rB],
                    stringRegistradores[aux->rC]);
                break;

            case 2:
                fprintf(arquivo, "%s %s %s %d\n",
                    stringInstrucoesAssembly[aux->inst],
                    stringRegistradores[aux->rA],
                    stringRegistradores[aux->rB],
                    aux->valRegs.imediato);
                break;
            
            case 3:
                fprintf(arquivo, "%s %s %d\n",
                    stringInstrucoesAssembly[aux->inst],
                    stringRegistradores[aux->rA],
                    aux->valRegs.imediato);
                break;

            case 4:
                fprintf(arquivo, "%s %d\n",
                    stringInstrucoesAssembly[aux->inst],
                    // stringRegistradores[aux->rA],
                    aux->valRegs.imediato);
                break;
        }

        aux = aux->prox; 
    }

    fclose(arquivo);
}

void criaLabel(char* nomeLabel){
    noLabel * novoLabel = (noLabel *) malloc(sizeof(noLabel));
    novoLabel->nLinha = nLinhaAssembly+1;
    novoLabel->info.enderecoLabel = getNumLabel(nomeLabel);
    novoLabel->tipo = 1; // Tipo de label
    
    if(listaLabels == NULL){
        novoLabel->prox = NULL;
        listaLabels = novoLabel;
    }
    else{
        novoLabel->prox = listaLabels;
        listaLabels = novoLabel;
    }
}

void matching(noInstrucoes * inicio){
    noInstrucoes * aux = inicio;
    while(aux !=NULL){
        if(aux->inst >= inst_beq && aux->inst <= inst_jump){
            /* Verifica se o label existe */
            noLabel * auxLabel = listaLabels;
            bool labelEncontrado = false;
            while(auxLabel != NULL){
                if(auxLabel->info.enderecoLabel == aux->valRegs.imediato){
                    //printf("Label L_%d encontrado na linha %d\n", auxLabel->info.enderecoLabel, auxLabel->nLinha);
                
                    labelEncontrado = true;
                    break;
                }
                auxLabel = auxLabel->prox;
            }
            if(!labelEncontrado){
                printf("Erro: Label %d nao encontrado na linha %d\n", aux->valRegs.imediato, nLinhaAssembly);
            }
            else{
                /* Se o label foi encontrado */
                aux->valRegs.imediato = auxLabel->nLinha - 1; /* Coloca o endereço do label na instrução */
            }
        }
        aux = aux->prox;
    }
}

void insereFuncNome(char * nomeFuncao){
    noLabel * novoLabel = (noLabel *) malloc(sizeof(noLabel));
    novoLabel->nLinha = nLinhaAssembly;
    novoLabel->info.nomeFunc = (char *) malloc(strlen(nomeFuncao) * sizeof(char));
    strcpy(novoLabel->info.nomeFunc, nomeFuncao);
    novoLabel->tipo = 0; // Tipo de label
    
    if(listaLabelsFuncoes == NULL){
        novoLabel->prox = NULL;
        listaLabelsFuncoes = novoLabel;
    }
    else{
        novoLabel->prox = listaLabelsFuncoes;
        listaLabelsFuncoes = novoLabel;
    }
}

void matchingFunc(noInstrucoes * inicio){
    noInstrucoes * aux = inicio;
    while(aux !=NULL){
        if(aux->inst == inst_jal){
            /* Verifica se o label existe */
            noLabel * auxLabel = listaLabelsFuncoes;
            bool labelEncontrado = false;
            while(auxLabel != NULL){
                if(strcmp(auxLabel->info.nomeFunc, aux->valRegs.endereco) == 0){
                    // printf("Funcao %s encontrada na linha %d\n", auxLabel->info.nomeFunc, auxLabel->nLinha);
                    labelEncontrado = true;
                    break;
                }
                auxLabel = auxLabel->prox;
            }
            if(!labelEncontrado){
                printf("Erro: Funcao %s nao encontrada na linha %d\n", aux->valRegs.endereco, nLinhaAssembly);
            }
            else{
                /* Se a funcao foi encontrada */
                // Aqui poderiamos colocar o endereço da função na instrução
                aux->valRegs.imediato = auxLabel->nLinha; 
            }
        }
        aux = aux->prox;
    }
}

void insereParam(registradores endReg){
    parametro *novo = (parametro *) malloc(sizeof(parametro));
    novo->endReg = endReg;
    if (listaParam == NULL) {
        novo->prox = NULL;
        listaParam = novo;
    }
    else{
        novo->prox = listaParam;
        listaParam = novo;
    }
}

void popParam(){
    /* */
    parametro *aux = listaParam;
    parametro * anterior = NULL;

    anterior = aux->prox;
    listaParam = anterior; /* Atualiza a lista de parametros */
    free(aux); /* Libera o primeiro parametro */
}

int getLinhaFunc(char * nomeFunc){
    noLabel *aux = listaLabelsFuncoes;
    while(aux != NULL){
        if(strcmp(aux->info.nomeFunc, nomeFunc) == 0){
            return aux->nLinha;
        }
        aux = aux->prox;
    }
    return 100000000;
}
/* Não colocamos essa porque ele já pega o objeto quádrupla direto */
// void getIntermed(QuadLista * inicio){}