# Brick Game - Battle Tank WW II

<p align="center">
  <img src="assets/imagens_extras/capa.png" alt="Capa do Jogo" width="600px"/>
</p>

Projeto de Computação Gráfica em C++ com OpenGL/GLUT.

---

## 🎮 Download Direto (Apenas Jogar)
Se você quer apenas jogar sem precisar compilar o código:  
👉 **[Baixe a versão pronta na aba Releases](https://github.com/rngneto/Brick-Game-Battle-Tank-WW-II/releases)** (já inclui o executável e todas as DLLs necessárias).

---

## 📸 Capturas de Tela

<p align="center">
  <img src="assets/imagens_extras/fase1.png" alt="Fase 1" width="48%"/>
  <img src="assets/imagens_extras/fase2.png" alt="Fase 2" width="48%"/>
</p>

---

## 🚀 Como Executar (Compilação a partir do Código-Fonte)

### Opção 1: Execução Rápida (Recomendado)
Dê **dois cliques** no arquivo **`RUN.bat`** na raiz do projeto.
* O script limpa compilações anteriores, compila o código-fonte com os recursos/ícone e executa o jogo automaticamente.

---

### Opção 2: Pelo VS Code
1. Abra a pasta do projeto no VS Code (`File > Open Folder`).
2. Pressione **`Ctrl + Shift + B`** (ou execute a tarefa padrão de compilação).
3. O jogo será compilado e iniciado imediatamente.

---

### Opção 3: Manual (Terminal MSYS2 UCRT64 / MinGW)
Caso prefira compilar via linha de comando:

1. Abra o terminal **MSYS2 UCRT64** ou Prompt com o MinGW configurado no PATH.
2. Navegue até a pasta do projeto e execute:
   ```bash
   mingw32-make clean
   mingw32-make
   ./BrickGame.exe