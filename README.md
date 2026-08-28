# Brick Game - Battle Tank WW II

Projeto de Computação Gráfica em C++ com OpenGL/GLUT.

---

## Como Executar

### Opção 1: Execução Rápida (Recomendado)
Dê **dois cliques** no arquivo **`RUN.bat`** na raiz do projeto.
* O script limpa compilações antigas, compila o código-fonte com os recursos/ícone e inicia o jogo automaticamente.

---

### Opção 2: Pelo VS Code
1. Abra a pasta do projeto no VS Code (`File > Open Folder`).
2. Pressione **`Ctrl + Shift + B`** (ou execute a tarefa padrão de compilação).
3. O jogo será compilado e iniciado imediatamente.

---

### Opção 3: Manual (Terminal MSYS2 UCRT64 / MinGW)
Caso prefira compilar via linha de comando:

1. Abra o terminal **MSYS2 UCRT64** ou Prompt com o MinGW no PATH.
2. Navegue até a pasta do projeto e execute:
   ```bash
   mingw32-make clean
   mingw32-make
   ./BrickGame.exe