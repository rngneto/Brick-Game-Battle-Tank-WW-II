#ifndef RENDERIZA_CENA_ESTADOS_H
#define RENDERIZA_CENA_ESTADOS_H

#include "renderizaCenaGlobals.h"
#include "renderizaCenaEfeitos.h"
#include "renderizaCenaDebriefing.h"

// Trata as telas que não são o gameplay em si (debriefing, vitória, menus).
// Retorna true se já desenhou e trocou os buffers, indicando que display()
// deve retornar imediatamente sem continuar o frame de jogo.
inline bool renderizaTelaEstadoNaoJogavel()
{
    // ========================================================================
    // 1. TELA DE DEBRIEFING (Resumo da Fase 1)
    // ========================================================================
    if (currentState == STATE_DEBRIEFING_FASE1)
    {
        glDisable(GL_FOG);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        RenderDebriefing();
        glutSwapBuffers();
        return true;
    }

    // ========================================================================
    // 2. TELA DE VITÓRIA DA FASE 2
    // ========================================================================
    if (currentState == STATE_VICTORY)
    {
        glDisable(GL_FOG);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        renderizaTelaVitoria();
        glutSwapBuffers();
        return true;
    }

    // ========================================================================
    // 3. PAREDÃO DO MENU / ESTADOS DE INTERFACE
    // ========================================================================
    if (currentState != STATE_PLAYING)
    {
        glDisable(GL_FOG);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f); 

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        menuUI.Render(currentState);
        
        cronometroFase1Ativo = false;

        glutSwapBuffers();
        return true; 
    }

    return false;
}

// Checagem rigorosa de vitória (primeiro passo do frame de jogo).
// Retorna true se a fase foi concluída agora (já disparou o redisplay),
// indicando que display() deve retornar sem continuar o frame.
inline bool checarVitoriaEAvancarFase()
{
    bool todosInimigosNormaisMortos = true;
    for (const auto &inimigo : listaInimigos)
    {
        if (inimigo.vidaRestante > 0)
        {
            todosInimigosNormaisMortos = false;
            break;
        }
    }

    bool fase1Concluida = (faseAtual == 1 && todosInimigosNormaisMortos && !tigerII.vivo);
    bool fase2Concluida = (faseAtual == 2 && todosInimigosNormaisMortos);

    if (fase1Concluida || fase2Concluida)
    {
        if (cronometroFase1Ativo) {
            auto agora = std::chrono::steady_clock::now();
            tempoDeJogoSegundos = std::chrono::duration<float>(agora - inicioFase1Time).count();
            cronometroFase1Ativo = false;
        }

        std::cout << "MISSAO CUMPRIDA COM SUCESSO!" << std::endl;

        if (!youWon)
        {
            youWon = true;

            // Toca o Tema da Vitória (TRACK10) exclusivamente ao concluir a Fase 2!
            if (fase2Concluida)
            {
                audioManager.playAudio(TRACK10);
            }
        }

        if (fase1Concluida)
        {
            fase2Desbloqueada = true; 
            DadosSave save = carregarProgresso();
            save.fase1Concluida = true;
            save.faseAtual = 2;
            salvarProgresso(save);

            currentState = STATE_DEBRIEFING_FASE1; 
            glutPostRedisplay();
            return true;
        }
        else if (fase2Concluida)
        {
            DadosSave save = carregarProgresso();
            save.jogoZerado = true;
            salvarProgresso(save);

            currentState = STATE_DEBRIEFING_FASE1; 
            glutPostRedisplay();
            return true;
        }
    }

    return false;
}

// Trata o minigame do gulag e a morte do jogador.
// Retorna true se já desenhou e trocou os buffers (ou já disparou o
// redisplay), indicando que display() deve retornar imediatamente.
inline bool gerenciarGulagEMorte()
{
    if (jogoNoGulag)
    {
        atualizarGulag();
        desenhaGulag();

        glutSwapBuffers();
        glutPostRedisplay();
        return true;
    }

    if (youDied || tanque.vidaRestante <= 0)
    {
        if (tentarAtivarGulag())
        {
            glutPostRedisplay();
            return true;
        }
        else
        {
            int w = glutGet(GLUT_WINDOW_WIDTH);
            int h = glutGet(GLUT_WINDOW_HEIGHT);
            desenhaTelaYouDied(w, h);
            glutSwapBuffers();
            return true; 
        }
    }

    return false;
}

#endif // RENDERIZA_CENA_ESTADOS_H