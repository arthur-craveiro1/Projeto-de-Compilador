@echo off
setlocal

if "%1"=="" (
    echo [ERRO] Voce precisa informar o arquivo de entrada!
    echo Exemplo: build.bat .\Exemplos\entrada_teste.txt
    exit /b 1
)

echo --- Gerando arquivos Bison ---
bison -d sintatico.y || goto erro

echo --- Gerando arquivos Flex ---
flex lexico.l || goto erro

echo --- Compilando lex.yy.c ---
gcc -c lex.yy.c sintatico.tab.c arvoreSintatica.c tabelaSimbolos.c semantico.c codInterm.c codAssembly.c codBinario.c|| goto erro

echo --- Compilando e linkando tudo ---
gcc -o teste lex.yy.o  sintatico.tab.o arvoreSintatica.o tabelaSimbolos.o semantico.o codInterm.o codAssembly.o codBinario.o main.c -lfl || goto erro

echo --- Executando o programa ---
.\teste.exe %1
goto fim

:erro
echo.
echo [ERRO] Houve um erro na compilacao ou execucao.
exit /b 1

:fim
endlocal
