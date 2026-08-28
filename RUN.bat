@echo off
chcp 65001 > nul

:: Prioriza o toolchain do MSYS2 UCRT64 sobre o Strawberry Perl
set PATH=C:\msys64\ucrt64\bin;%PATH%

echo Limpando compilações anteriores...
mingw32-make clean

echo.
echo Compilando o projeto...
mingw32-make

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ❌ Erro na compilação! Verifique as mensagens acima.
    pause
    exit /b %ERRORLEVEL%
)

echo.
echo Executando Brick Game...
BrickGame.exe