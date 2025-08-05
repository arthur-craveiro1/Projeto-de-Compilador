#include "global.h"
#include "codInterm.h"
#include <string.h>
#include "tabelaSimbolos.h"


static int qtdeReg = 32;
static int * regUso;
static int qtdeLabel=0;

Endereco atual; 
QuadLista *inicioQuadruplas = NULL;

const char * stringInstrucoes[] = {
    "add", "sub", "mult", "div", 
    "loadVar", "loadAd", "store", "move", "halt", "nops",
    "seq", "sne", "sgt", "sge", "slt", "sle",
    "jump", "jumpReg", "JumpLink",
    "IN", "OUT", "alocaMemVar","alocaMemVet",
    "IfFalse", "label_op", "funInicio", "funFim", "loadVet", "param", "call", "stack", "pop"
};

static inline bool is_temp_register(const char *str) {
    return strncmp(str, "$t_", 3) == 0;
}


char* solicitaRegTemp(){
    /* Solicita o nome do registrador temporario */
    int reg=0;
    for(int i=0; i<qtdeReg; i++){
    /* Busca no vetor de registradores em uso, algum que não tenha sido utilizado ainda */
        if(regUso[i] == 0){
            regUso[i] = 1;
            reg = i;
            break;
        }
    }
    char* regTemp = (char *) malloc(6*sizeof(char)); // Aloca espaço para o nome do registrador temporário
    sprintf(regTemp, "$t_%d", reg); /* ALTERAR AQUI NOME PRA DIFERENCIAR OS VALORES */
    return regTemp;
}

void freeReg(char * reg){
    char lbl[6];
    int indexReg = -1;
    if(!is_temp_register(reg)) return;
    strcpy(lbl, reg);

    lbl[0]='0';
    lbl[1]='0';
    lbl[2]='0';

    indexReg = atoi(lbl);
    regUso[indexReg] = 0;
}

void empilhaParam(){
    Endereco e1, e2, e3;
    e2.tipo = Vazio;
    e3.tipo = Vazio;
    for(int i=0; i < qtdeReg ; i++){
        if(regUso[i] == 1){
            e1.tipo = Const;
            e1.conteudo.val = i;
            inserirNo(stack, e1, e2, e3);
        }
    }
}

void desempilhaParam(){
    Endereco e1, e2, e3;
    e2.tipo = Vazio;
    e3.tipo = Vazio;
    for(int i=qtdeReg-1; i >= 0 ; i--){
        if(regUso[i] == 1){
            e1.tipo = Const;
            e1.conteudo.val = i;
            inserirNo(pop, e1, e2, e3);
        }
    }
}
char *createLabel() {
    // Reserva espaço suficiente: "L_" + int convertido em string (até 10 dígitos) + \0
    char *temp = (char *) malloc(16 * sizeof(char));
    if (temp == NULL) {
        perror("Erro ao alocar memória");
        exit(EXIT_FAILURE);
    }

    sprintf(temp, "L_%d", qtdeLabel++);
    return temp;
}

void inserirNo(instrucoes op, Endereco e1, Endereco e2, Endereco e3){
    QuadLista *novo = (QuadLista*) malloc(sizeof(QuadLista));
    novo->op = op;
    novo->end1 = e1;
    novo->end2 = e2;
    novo->end3 = e3;
    novo->prox = NULL;

    if(inicioQuadruplas == NULL){
        inicioQuadruplas = novo;
    }else{
        QuadLista *temp = inicioQuadruplas;
        while(temp->prox != NULL){
            temp = temp->prox;
        }
        temp->prox = novo;
    }

    if(op == add || op == mult || op == sub || op == div1 || op == slt || 
		op == sgt || op == sle || op == sge || op == seq || op == sne){
            // if(e1.tipo == String){
            //     freeReg(e1.conteudo.nome);
            // }
            if(e2.tipo == String){
                freeReg(e2.conteudo.nome);
            }
            if(e3.tipo == String){
                freeReg(e3.conteudo.nome);
            }
        }
        else if(op == store){
            if(e2.tipo == String){
                freeReg(e2.conteudo.nome);
            }
            if(e3.tipo == String){
                freeReg(e3.conteudo.nome);
            }
        }
        else if(op == move){
            freeReg(e2.conteudo.nome);
        // } else if(op == pop){
        //     freeReg(e1.conteudo.nome);
        } else if(op == IfFalse){
            freeReg(e1.conteudo.nome);
        }
    
}

instrucoes getOp(char * lexema){
    if(strcmp(lexema, "SOMA") == 0) return add;
    else if(strcmp(lexema, "SUB") == 0) return sub;
    else if(strcmp(lexema, "MULT") == 0) return mult;
    else if(strcmp(lexema, "DIV") == 0) return div1;
    else if(strcmp(lexema, "MEOI") == 0) return sle;
    else if(strcmp(lexema, "MAIOR")==0) return sgt;
    else if(strcmp(lexema, "MENOR")==0) return slt;
    else if(strcmp(lexema, "MAOI")==0) return sge;
    else if(strcmp(lexema, "IGUAL")==0) return seq;
    else if(strcmp(lexema, "DIF")==0) return sne; //set not equal
}

static void geraExp(PonteiroNo t, PonteiroItem* tabela){
    Endereco e1;
    Endereco e2;
    Endereco e3;
    Endereco eTemp;
    char * regTemp;
    char * nomeTemp;
    int qtdeParametros = 0;
    PonteiroNo temp;

    switch (t->tipoExpressao){
        case IdK:
            //adicionar o no de loadVar e alterar o endereco atual
            //escopo registrador variavel
            //colocar o escopo ANTES de chamar geraCod, pq ele esta no pai
            //AO inves de pegar o escopo do no da Arvore, pegar o escopo da tabela de simbolos
            e1.tipo = String;
            int verificaEscopo = getEscopo(tabela, t->lexema, t->indiceEscopo);
            // printf("valor do escopo eh %d\n", verificaEscopo);
            if(verificaEscopo == -1){   
                e1.conteudo.nome = (char*) malloc(strlen(t->indiceEscopo)*sizeof(char));
                //strcpy(e1.conteudo.nome, t->indiceEscopo);
            }
            if(!verificaEscopo){
                e1.conteudo.nome = (char*) malloc(strlen(t->indiceEscopo)*sizeof(char));
                strcpy(e1.conteudo.nome, t->indiceEscopo);
            } else if(verificaEscopo) {
                e1.conteudo.nome = (char*) malloc(strlen("global")*sizeof(char));
                strcpy(e1.conteudo.nome, "global");
            }
            // strcpy(e1.conteudo.nome, t->indiceEscopo);
            e2.tipo = String;
            nomeTemp = solicitaRegTemp();
            e2.conteudo.nome = (char*) malloc(strlen(nomeTemp)*sizeof(char));
            strcpy(e2.conteudo.nome, nomeTemp);
            e3.tipo = String;
            e3.conteudo.nome = (char*) malloc(strlen(t->lexema)*sizeof(char));
            strcpy(e3.conteudo.nome, t->lexema);
            inserirNo(loadVar,e1,e2,e3);
            atual = e2;
        break;

        case OpK:
            /* Gera código da expressão filho */
            strcpy(t->filho[0]->indiceEscopo, t->indiceEscopo);
            geraCod(t->filho[0], tabela);
            e2 = atual;
            /* Gera código do filho seguinte */
            strcpy(t->filho[1]->indiceEscopo, t->indiceEscopo);
            geraCod(t->filho[1], tabela);
            e3 = atual;
            nomeTemp = solicitaRegTemp(); // Solicita um registrador temporário
            e1.tipo = String;
            e1.conteudo.nome = (char*) malloc(strlen(nomeTemp)*sizeof(char));
            strcpy(e1.conteudo.nome, nomeTemp);
            /* Tiramos o addi e subi mas ai quando for no tradutor a gente pensa num jeito de implementar */
            atual = e1; // Atualiza o endereço atual
            inserirNo(getOp(t->lexema), e1, e2, e3); // Gera código da operação
            // freeReg(nomeTemp);
            break;
        case OpRel:
            /* Gera código da expressão filho */
            strcpy(t->filho[0]->indiceEscopo, t->indiceEscopo);
            geraCod(t->filho[0], tabela);
            e2 = atual;
            /* Gera código do filho seguinte */
            strcpy(t->filho[1]->indiceEscopo, t->indiceEscopo);
            geraCod(t->filho[1], tabela);
            e3 = atual;
        

            nomeTemp = solicitaRegTemp(); // Solicita um registrador temporário
            e1.tipo = String;
            e1.conteudo.nome = (char*) malloc(strlen(nomeTemp)*sizeof(char));
            strcpy(e1.conteudo.nome, nomeTemp);
            /* Tiramos o addi e subi mas ai quando for no tradutor a gente pensa num jeito de implementar */
            atual = e1; // Atualiza o endereço atual
            inserirNo(getOp(t->lexema), e1, e2, e3); // Gera código da operação
            // freeReg(nomeTemp);
            break;
        case AssignK:
            //verifica se o lado direito da atribuicao eh um IdK
            strcpy(t->filho[1]->indiceEscopo, t->indiceEscopo);
            geraCod(t->filho[1], tabela); // Gera código do lado direito da atribuição
            e3 = atual; // Atualiza o endereço do lado direito
            /* Gera código da atribuição */
            
            if(t->filho[0]->tipoExpressao == IdK){ /* Gera para se for uma variavel implementar vetor dps*/
                e1.tipo = String;
                int verificaEscopo =  getEscopo(tabela, t->filho[0]->lexema, t->filho[0]->indiceEscopo);
                if(verificaEscopo == 0){
                    e1.conteudo.nome = (char*) malloc(strlen(t->filho[0]->indiceEscopo)*sizeof(char));
                    strcpy(e1.conteudo.nome, t->filho[0]->indiceEscopo);
                } else if(verificaEscopo){
                    e1.conteudo.nome = (char*) malloc(strlen("global")*sizeof(char));
                    strcpy(e1.conteudo.nome, "global");
                }
                e2.tipo = String;
                e2.conteudo.nome = (char*) malloc(strlen(t->filho[0]->lexema)*sizeof(char));
                strcpy(e2.conteudo.nome, t->filho[0]->lexema);
                inserirNo(store, e1, e2, e3); // Gera código de atribuição
            }
            else if(t->filho[0]->tipoExpressao == VetorK){
                /* store escopo, r_endereco, r_dado
                * r_endereco -> base do vetor + indice
                * r_dado -> já foi gerado e3 
                * */
                
                //tratamento do vetor quando ele ta do lado esquerdo da operacao
                //precisamos pegar o ENDERECO da base do vetor com o deslocamento do indice
                int verificaEscopo =  getEscopo(tabela, t->filho[0]->lexema, t->filho[0]->indiceEscopo);
                e1.tipo = String;
                if(verificaEscopo == 0){
                    e1.conteudo.nome = (char*) malloc(strlen(t->indiceEscopo)*sizeof(char));
                    strcpy(e1.conteudo.nome, t->indiceEscopo);       
                }
                else{
                    e1.conteudo.nome = (char*) malloc(strlen("global")*sizeof(char));
                    strcpy(e1.conteudo.nome, "global");
                }
                regTemp = solicitaRegTemp(); // Solicita um registrador temporário
                e2.tipo = String;
                e2.conteudo.nome = (char*) malloc(strlen(regTemp)*sizeof(char));
                strcpy(e2.conteudo.nome, regTemp);
                /* Como o e3 tá com o valor do lado direito do assign, usamos esse temporário pra não mexer com isso */
                eTemp.tipo = String;
                eTemp.conteudo.nome = (char*) malloc(strlen(t->filho[0]->lexema)*sizeof(char));
                strcpy(eTemp.conteudo.nome, t->filho[0]->lexema);
                inserirNo(loadVar, e1, e2, eTemp);     //pega a base do vetor

                geraCod(t->filho[0]->filho[0], tabela); //gera o codigo do indice do vetor
                eTemp = atual;
                e2.tipo = String;
                e3.tipo = String;
                inserirNo(add, e2, e2, eTemp);
                
                inserirNo(store, e1, e2, e3);
            }
            break;
        case ConstK:
                e1.tipo = Vazio; /* Colocar aqui o escopo caso necessário */
                
                e2.tipo = String;
                nomeTemp = solicitaRegTemp();
                e2.conteudo.nome = (char*) malloc(strlen(nomeTemp)*sizeof(char));
                strcpy(e2.conteudo.nome, nomeTemp);

                e3.tipo = Const;
                e3.conteudo.val = atoi(t->lexema);
                atual = e2; // Atualiza o endereço atual
                inserirNo(loadVar, e1, e2, e3); // Gera código de atribuição
                // freeReg(nomeTemp);
                
            break;
        case VetorK:
            /* LoadVet temp_dest, vet, i */

            e1.tipo = String;
            regTemp = solicitaRegTemp(); // Solicita um registrador temporário
            e1.conteudo.nome = (char*) malloc(strlen(regTemp)*sizeof(char));
            strcpy(e1.conteudo.nome, regTemp);

            /* Load Var com o endereço base do vetor 
               * loadVar escopo, $t0, a */

             
            
            e1.tipo = String;
            int verifica_Escopo = getEscopo(tabela, t->lexema, t->indiceEscopo);
            //printf("Verifica escopo pra ver se eh aqui mesmo escopo: %s  lexema: %s  verifica_Escopo: %d\n", t->indiceEscopo, t->lexema, verifica_Escopo);
            if(verificaEscopo == 0){
                e1.conteudo.nome = (char*) malloc(strlen(t->indiceEscopo)*sizeof(char));
                strcpy(e1.conteudo.nome, t->indiceEscopo);
            }
            else if(verifica_Escopo == 1){
                e1.conteudo.nome = (char*) malloc(strlen("global")*sizeof(char));
                strcpy(e1.conteudo.nome, "global");
            }
            else{
                e1.conteudo.nome = (char*) malloc(strlen(t->indiceEscopo)*sizeof(char));
                strcpy(e1.conteudo.nome, t->indiceEscopo);
            }
            
            e2.tipo = String;
            regTemp = solicitaRegTemp();
            e2.conteudo.nome = (char*) malloc(strlen(regTemp)*sizeof(char));
            strcpy(e2.conteudo.nome, regTemp);

            e3.tipo = String;
            e3.conteudo.nome = (char*) malloc(strlen(t->lexema)*sizeof(char));
            strcpy(e3.conteudo.nome, t->lexema);

            inserirNo(loadVar, e1, e2, e3);
            
            geraCod(t->filho[0], tabela);
            e3=atual; //endereco do registrador DO deslocamento
            //assumimos que o primeiro regTempo NAO foi desalocado
            regTemp = solicitaRegTemp();
            e1.tipo = String;
            e1.conteudo.nome = (char*) malloc(strlen(regTemp)*sizeof(char));
            strcpy(e1.conteudo.nome, regTemp);

            e1 = e2;

            inserirNo(add, e1, e2, e3);
            
            atual = e1;

            e2 = e1;


            regTemp = solicitaRegTemp();
            e1.tipo = String;
            e1.conteudo.nome = (char*) malloc(strlen(regTemp)*sizeof(char));
            strcpy(e1.conteudo.nome, regTemp);

            e3.tipo = Vazio;

            inserirNo(loadVet, e1, e2, e3);
            freeReg(regTemp);
            break;
            
        case NuloExp:
            printf("Erro: NuloExp\n");
            break;
        case AtivK:
            if(t->filho[0] != NULL){
                    temp = t->filho[0];
                    while(temp != NULL){
                        qtdeParametros++;
                        geraExp(temp, tabela); //ELE NAO PODE IR PARA OS IRMAOS
                        e1 = atual;
                        e2.tipo = Vazio;
                        e3.tipo = Vazio;
                        inserirNo(param, e1, e2, e3); // Gera código de atribuição
                        temp = temp->irmao;
                    }
                    e1.tipo = String;
                    e1.conteudo.nome = (char*) malloc(strlen(t->lexema)*sizeof(char));
                    e1.conteudo.nome = t->lexema;

                    e2.tipo = Const;
                    e2.conteudo.val = qtdeParametros;
                    e3.tipo = Vazio;

                    char verOutput[10] = "output";
                    char verInput[10] = "input";
                    
                    if(strcmp(verOutput,e1.conteudo.nome) != 0 && strcmp(verInput,e1.conteudo.nome) != 0){
                        empilhaParam();
                    }
                    inserirNo(call, e1, e2, e3);
                    if(strcmp(verOutput,e1.conteudo.nome) != 0 && strcmp(verInput,e1.conteudo.nome) != 0){
                        desempilhaParam();
                    }
                    atual.tipo = String;
                    char endReturn [10] = "$t_28";
                    atual.conteudo.nome = (char*)malloc(strlen(endReturn)*sizeof(char));
                    strcpy(atual.conteudo.nome, endReturn);
            }
            else{
                e1.tipo = String;
                e1.conteudo.nome = (char*) malloc(strlen(t->lexema)*sizeof(char));
                strcpy(e1.conteudo.nome, t->lexema);

                e2.tipo = Const;
                e2.conteudo.val = 0; // Função sem parâmetros
                e3.tipo = Vazio;

                char verOutput[10] = "output";
                char verInput[10] = "input";
                
                if(strcmp(verOutput,e1.conteudo.nome) != 0 && strcmp(verInput,e1.conteudo.nome) != 0){
                    empilhaParam();
                }
                inserirNo(call, e1, e2, e3);
                if(strcmp(verOutput,e1.conteudo.nome) != 0 && strcmp(verInput,e1.conteudo.nome) != 0){
                    desempilhaParam();
                }
                atual.tipo = String;
                char endReturn [10] = "$t_28";
                atual.conteudo.nome = (char*)malloc(strlen(endReturn)*sizeof(char));
                strcpy(atual.conteudo.nome, endReturn);
            }
            break;
        default:
            break;
    }
}

static void geraStmt(PonteiroNo t, PonteiroItem* tabela){
    Endereco e1;
    Endereco e2;
    Endereco e3;
    Endereco atribuicao;
    PonteiroNo* temp;

    switch (t->tipoDeclaracao){
    case IfK:
        /* Gera código da comparação do IF */
        geraCod(t->filho[0], tabela);
        e1 = atual;

        Endereco casoFalso; // endereco pra onde o if vai caso falso
        char* destinoLabel = createLabel(); // cria label de destino
        casoFalso.tipo = String;
        casoFalso.conteudo.nome = malloc(strlen(destinoLabel)*sizeof(char));
        strcpy(casoFalso.conteudo.nome, destinoLabel);
        e2.tipo = Vazio;
        inserirNo(IfFalse, e1, casoFalso, e2);

        /* Gera código do IF falso */
        geraCod(t->filho[1], tabela);

        if(t->filho[2] == NULL){
            e1.tipo = Vazio;
            e2.tipo = Vazio;
            inserirNo(label_op, casoFalso, e1, e2);
        }
        else{
            /* Gera código do ELSE */
            destinoLabel = createLabel(); // cria label de destino
            /* Define o endereco do fim do else */
            Endereco fimElse;
            fimElse.tipo = String;
            fimElse.conteudo.nome = malloc(strlen(destinoLabel)*sizeof(char));
            strcpy(fimElse.conteudo.nome, destinoLabel);
            e2.tipo = Vazio;
            e3.tipo = Vazio;

            inserirNo(jump, fimElse, e2, e3); // pula o fim do else
            inserirNo(label_op, casoFalso, e2, e3); // label do else
            geraCod(t->filho[2], tabela); // gera o código do else
            inserirNo(label_op, fimElse, e2, e3); // label do fim do else

        }
        break;
    case WhileK:
        ;
        /* Gera quadrupla pra label */
        char * inicioWhile;
        inicioWhile = createLabel(); // cria label de destino
        Endereco inicioWhileLabel;
        char * nomeInicioWhile = malloc(strlen(inicioWhile)*sizeof(char));
        strcpy(nomeInicioWhile, inicioWhile);
        inicioWhileLabel.tipo = String;
        inicioWhileLabel.conteudo.nome = nomeInicioWhile;
        e1.tipo = Vazio;
        e2.tipo = Vazio;
        inserirNo(label_op, inicioWhileLabel, e1, e2); // label do while
        /* Gera código pro expressao do while*/
        
        geraCod(t->filho[0], tabela);
        
        e1 = atual;
        Endereco fimWhile; // endereco pra onde o while vai caso falso
        destinoLabel = createLabel(); // cria label de destino
        fimWhile.tipo = String;
        fimWhile.conteudo.nome = malloc(strlen(destinoLabel)*sizeof(char));
        strcpy(fimWhile.conteudo.nome, destinoLabel);

        e2.tipo = Vazio;
        inserirNo(IfFalse, e1, fimWhile, e2);

        geraCod(t->filho[1], tabela); // gera o código do corpo do while

        Endereco loopWhile; // jump incondicional pro inicioQuadruplas do while
        e3.tipo = Vazio;
        inserirNo(jump, inicioWhileLabel, e2, e3); // pula o fim do while
        inserirNo(label_op, fimWhile, e2, e3); // label do fim do while
        break;

    case VarDeclK:
        //Declaracao do escopo (e1)
        e1.tipo = String;
        e1.conteudo.nome = (char*)malloc(strlen(t->indiceEscopo)*sizeof(char));
        strcpy(e1.conteudo.nome, t->indiceEscopo);

        //Nome da variavel (e2)
        e2.tipo = String;
        e2.conteudo.nome = (char*)malloc(strlen(t->filho[0]->lexema)*sizeof(char));
        strcpy(e2.conteudo.nome, t->filho[0]->lexema);

        e3.tipo = Vazio;
        inserirNo(alocaMemVar, e1, e2, e3);
        break;

    case VetDeclK: 
        //Declaracao do escopo (e1)
        e1.tipo = String;
        e1.conteudo.nome = (char*)malloc(strlen(t->indiceEscopo)*sizeof(char));
        strcpy(e1.conteudo.nome, t->indiceEscopo);

        //Nome do vetor (e2)
        e2.tipo = String;
        e2.conteudo.nome = malloc(strlen(t->filho[0]->lexema)*sizeof(char));
        strcpy(e2.conteudo.nome, t->filho[0]->lexema);

        //Tamanho do vetor (e3)
        e3.tipo = Const;
        if(t->filho[1] != NULL){
            e3.conteudo.val = atoi(t->filho[1]->lexema);
        }else{
            //caso invalido, vetor sem tamanho definido
            e3.conteudo.val = -1;	
        }
        inserirNo(alocaMemVet, e1, e2, e3);
        break;

    case FunDeclK:
        // geraCod(t->filho[1]); // gera o codigo do corpo da funcao
        e1.tipo = String;   //nome da funcao
        e1.conteudo.nome = (char*)malloc(strlen(t->filho[1]->lexema)*sizeof(char));
        strcpy(e1.conteudo.nome, t->filho[1]->lexema);
        e2.tipo = Vazio;
        e3.tipo = Vazio;

        inserirNo(funInicio, e1, e2, e3); // gera quadrupla de inicioQuadruplas da funcao
        // printf("Gerando codigo da funcao %s\n", t->filho[1]->lexema);
        geraCod(t->filho[0], tabela); // gera o codigo dos parametros da funcao
        geraCod(t->filho[1]->filho[0], tabela); // gera o codigo do retorno da funcao
        liberaRegFimFuncao();
        inserirNo(funFim, e1, e2, e3); // gera quadrupla de fim da funcao
        break;

    case VarParamK:
    //Declaracao do escopo (e1)
        e1.tipo = String;
        e1.conteudo.nome = (char*)malloc(strlen(t->indiceEscopo)*sizeof(char));
        strcpy(e1.conteudo.nome, t->indiceEscopo);

        //Nome da variavel (e2)
        e2.tipo = String;
        e2.conteudo.nome = (char*)malloc(strlen(t->filho[0]->lexema)*sizeof(char));
        strcpy(e2.conteudo.nome, t->filho[0]->lexema);

        e3.tipo = Vazio;
        inserirNo(alocaMemVar, e1, e2, e3);
        break;

    case VetParamK: 
        //Declaracao do escopo (e1)
        e1.tipo = String;
        e1.conteudo.nome = (char*)malloc(strlen(t->indiceEscopo)*sizeof(char));
        strcpy(e1.conteudo.nome, t->indiceEscopo);
        //printf("Escopo do VetParamK: %s", t->indiceEscopo);
        //Nome do vetor (e2)
        e2.tipo = String;
        e2.conteudo.nome = (char*)malloc(strlen(t->filho[0]->lexema)*sizeof(char));
        strcpy(e2.conteudo.nome, t->filho[0]->lexema);

        //Tamanho do vetor (e3)
        e3.tipo = Const;
        if(t->filho[1] != NULL){
            e3.conteudo.val = atoi(t->filho[1]->lexema);
        }else{
            //caso invalido, vetor sem tamanho definido
            e3.conteudo.val = -1;	
        }
        inserirNo(alocaMemVet, e1, e2, e3);
        break;
    case ParamVoid:
        break;
    case ReturnINT:
        if(t->filho[0] != NULL){
            e1.tipo = String;
            if(t->filho[0]->tipoExpressao == IdK){
                int verificaEscopo = getEscopo(tabela, t->filho[0]->lexema, t->indiceEscopo);
                if(!verificaEscopo){
                    e1.conteudo.nome = (char*)malloc(strlen(t->indiceEscopo)*sizeof(char));
                    strcpy(e1.conteudo.nome, t->indiceEscopo);
                } else{
                    e1.conteudo.nome = (char*)malloc(strlen("global")*sizeof(char));
                    strcpy(e1.conteudo.nome, "global");
                }
            }
            else{
                e1.tipo = Vazio;
            }
            strcpy(t->filho[0]->indiceEscopo, t->indiceEscopo);
            geraCod(t->filho[0], tabela);
            e2 = atual;
    

            e3.tipo = String;

            char endReturn [10] = "$t_28";
            e3.conteudo.nome = (char*)malloc(strlen(endReturn)*sizeof(char));
            strcpy(e3.conteudo.nome, endReturn);

            inserirNo(move, e1, e2, e3); // gera quadrupla de retorno da funcao
        } 
        break;

    case ReturnVOID:
        // printf("Gerando codigo de retorno void\n");
        break;

    case NuloDecl:
        printf("Erro: NuloDecl\n");
        break;
    default:
        break;
    }

}

 void geraCod(PonteiroNo t, PonteiroItem* tabela){
    if(t != NULL){
        printf(" ", t->lexema);
        switch(t->tipo){
            case DECLARACAO:
                geraStmt(t, tabela);
                break;
            case EXPRESSAO:
                geraExp(t, tabela);
                // printf("\nGerando codigo de declaracao\n");
                break;
            case NENHUM:
                printf("\ntipo nenhum\n");
                break;
            default:
                printf("Erro: tipo de no invalido na geracao de codigo intermediario\n");
                break;
        }
        geraCod(t->irmao, tabela);
    }
    // printf()
}

void imprimeIntermed(){
    FILE* arq = fopen("Resultados/codIntermediario.txt", "w");
    if(arq == NULL){
        printf("Erro ao abrir arquivo de saida\n");
        return;
    }
    QuadLista *temp = inicioQuadruplas;

    do{
        fprintf(arq, "%s ", stringInstrucoes[temp->op]);
        switch (temp->end1.tipo){
        case Vazio:
        fprintf(arq, "___, ");
            break;
        case Const:
            fprintf(arq, "%d ", temp->end1.conteudo.val);
            break;
        case String:
            fprintf(arq, "%s, ", temp->end1.conteudo.nome);
            break;
        default:
            break;
        }
        switch (temp->end2.tipo){
        case Vazio:
            fprintf(arq, "___, ");
            break;
        case Const:
            fprintf(arq, "%d, ", temp->end2.conteudo.val);
            break;
        case String:
            fprintf(arq, "%s, ", temp->end2.conteudo.nome);
            break;
            default:
            break;
        }
        switch (temp->end3.tipo){
        case Vazio:
            fprintf(arq, "___\n");
            break;
        case Const:
            fprintf(arq, "%d\n", temp->end3.conteudo.val);
            break;
        case String:
            fprintf(arq, "%s\n", temp->end3.conteudo.nome);
            break;
            default:
            break;
        }
        temp = temp->prox;

    }while(temp != NULL);
    printf("\nCodigo Intermediario gerado com sucesso!\n");
}

QuadLista * criaCodIntermed(PonteiroNo arvoreSintatica, PonteiroItem *tabela){
    // Inicializa o vetor de registradores em uso
    regUso = (int*) malloc(qtdeReg*sizeof(int));
    for(int i=0; i<qtdeReg; i++){
        regUso[i] = 0;
    }

    // Gera o código intermediário a partir da árvore sintática
    geraCod(arvoreSintatica, tabela);
    // printf("Chegou aqui\n");
    imprimeIntermed(); // Imprime o código intermediário gerado
    // desalocaCodIntermed(); // Desaloca a lista de quadruplas
    //printf("chegou aqui\n");
    return inicioQuadruplas;
}

void liberaRegFimFuncao(){
    for(int i=0; i<qtdeReg; i++){
        regUso[i] = 0;
    }
}

void liberaListaQuadruplas(){
    QuadLista *temp;
    while(inicioQuadruplas != NULL){
        temp = inicioQuadruplas;
        inicioQuadruplas = inicioQuadruplas->prox;
        free(temp->end1.conteudo.nome);
        free(temp->end2.conteudo.nome);
        free(temp->end3.conteudo.nome);
        free(temp);
    }
}
//verifica se o escopo da variavel eh o escopo onde ela esta sendo usada OU global
int getEscopo(PonteiroItem *tabela, char *nomeVariavel, char *escopo){
    int indice = indHash(nomeVariavel);
    PonteiroItem item = tabela[indice];

    //printf("Item: %s \n", item->nomeIdentificador);

    if(item == NULL){
        printf("Tente novamente mais tarde: %s \n", nomeVariavel);
        return -1;
    }
    else{
        while(item != NULL && strcmp(item->nomeIdentificador, nomeVariavel) != 0){
            item = item->proximo;
        }
        if(strcmp(item->escopo, escopo) == 0){/* Significa que é do escopo que foi chamado */
            return 0;       //escopo eh esse mesmo
        }
        else if(strcmp(tabela[indice]->escopo, "global") == 0){
            return 1;       //escopo eh global
        }
    }
    return 0;          //escopo nao encontrado
}