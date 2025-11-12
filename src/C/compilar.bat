@echo off
echo Procurando arquivos C...
dir /s *.c

echo.
echo Tentando compilar...
if exist "src\C\main.c" (
    echo Encontrado em src\C\
    cd src\C
    gcc -o main.exe main.c autenticacao.c academico.c integracao_python.c arquivos.c -I .
    if exist "main.exe" (
        echo ✅ Compilacao bem-sucedida!
        echo Executando sistema...
        main.exe
    ) else (
        echo ❌ Erro na compilacao
    )
) else if exist "main.c" (
    echo Encontrado na pasta atual
    gcc -o main.exe main.c autenticacao.c academico.c integracao_python.c arquivos.c -I .
    if exist "main.exe" (
        echo ✅ Compilacao bem-sucedida!
        echo Executando sistema...
        main.exe
    ) else (
        echo ❌ Erro na compilacao
    )
) else (
    echo ❌ Nenhum arquivo main.c encontrado
    pause
)