# Projeto de um compilador para a linguagem C-
Este repósitorio contém todo o código fonte de um compilador para a linguagem C-, um subconjunto do C com as regras gramaticais definidas pelo livro Compiladores: Princípios e Práticas de Kenneth C. Louden.

## Fase de Análise
A fase de análise lê o código fonte e verifica se sua estrutura segue as regras gramaticais definidas pela linguagem. Inclui três partes principais: análise léxica, sintática e semântica. A análise léxica foi feita com o programa Flex e seu código está em ``lexico.l``. A análise sintática foi feita utilizando o programa Bison e seu código está em ``sintatico.y``.  A análise semântica foi desenvolvida nos arquivos ``semantico.c`` e ``tabelaSimbolos.c``.

## Fase de Síntese
Depois das verificações necessárias para garantir que o código esteja corretamente escrito e não possua erros de qualquer tipo, a fase de síntese transforma o código fonte em código de máquina, a partir de estruturas criadas na Análise como a Árvore de Análise Sintática(AAS).
Para este projeto, a AAS foi usada para criar o código intermediário, que então é traduzido para o código Assembly do processador desenvolvido na disciplina de Laboratório de Arquitetura e Organização de Computadores. Dessa forma, todas as instruções do código Assembly foram criadas e implementadas em uma máquina real em Verilog. A partir do código Assembly, a tradução para o código binário executável foi implementada.

## Exemplos
Os exemplos apresentados são códigos em C- que podem ser compilados para verificação pelos arquivos presentes na pasta de Resultados.

## Execução
O arquivo ``script.bat`` foi criado para auxiliar a compilação do projeto como um todo.