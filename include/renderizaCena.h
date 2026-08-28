#ifndef RENDERIZA_CENA_H
#define RENDERIZA_CENA_H

#include "renderizaCenaGlobals.h"
#include "renderizaCenaEfeitos.h"
#include "renderizaCenaDebriefing.h"
#include "renderizaCenaEstados.h"
#include "renderizaCenaMundo.h"
#include "renderizaCenaEntidades.h"
#include "renderizaCenaOverlays.h"

inline void display()
{
    // Telas que não são o gameplay em si (debriefing, vitória, menus).
    if (renderizaTelaEstadoNaoJogavel())
        return;

    // Checagem rigorosa de vitória (primeiro passo do frame de jogo).
    if (checarVitoriaEAvancarFase())
        return;

    if (faseAtual == 1 && !cronometroFase1Ativo && !youWon && !youDied)
    {
        inicioFase1Time = std::chrono::steady_clock::now();
        cronometroFase1Ativo = true;
        tempoDeJogoSegundos = 0.0f;
    }

    // Minigame do gulag / morte do jogador.
    if (gerenciarGulagEMorte())
        return;

    atualizaTodasAsIAsInimigas();
    atualizaDueloChefoes();

    if (faseAtual == 1)
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    }
    else
    {        
        glClearColor(0.12f, 0.01f, 0.01f, 1.0f);
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    int windowWidth = glutGet(GLUT_WINDOW_WIDTH);
    int windowHeight = glutGet(GLUT_WINDOW_HEIGHT);

    aplicarCamera(windowWidth, windowHeight);

    // Cenário de fundo (mesa/terreno, fog, iluminação) + cálculo do "mode".
    GLuint mode = desenhaCenarioDeFundo();

    // Tanques, esferas, colisões e munição.
    desenhaEntidadesCena(mode);

    // Filtro noturno, HUD e mira.
    desenhaOverlaysFinaisCena(windowWidth, windowHeight);

    glutSwapBuffers();
    glutPostRedisplay();
}

#endif // RENDERIZA_CENA_H