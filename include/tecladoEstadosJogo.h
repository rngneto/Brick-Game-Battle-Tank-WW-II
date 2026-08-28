#ifndef TECLADO_ESTADOS_JOGO_H
#define TECLADO_ESTADOS_JOGO_H

#include "tecladoComum.h"

inline bool processaTeclaDebriefing(unsigned char key)
{
    if (key == SPACE)
    {
        if (faseAtual == 1)
        {
            faseAtual = 2; // Avança para a fase 2
            
            // Salva o progresso e desbloqueia a fase 2 no save
            DadosSave save = carregarProgresso();
            save.fase1Concluida = true;
            save.faseAtual = 2;
            salvarProgresso(save);

            ResetGame(); // Reseta as entidades e posições para a fase 2
            currentState = STATE_PLAYING; // Vai direto pro gameplay!
        }
        else if (faseAtual == 2)
        {
            currentState = STATE_VICTORY;
        }
        else
        {
            currentState = STATE_MENU;
        }
        glutPostRedisplay();
        return true;
    }
    else if (key == 'm' || key == 'M')
    {
        currentState = STATE_MENU;
        glutPostRedisplay();
        return true;
    }
    return false;
}

// ============================================================================
// TELA DE VITÓRIA DA FASE 2
// ============================================================================
inline bool processaTeclaVitoria(unsigned char key)
{
    if (key == SPACE || key == 'm' || key == 'M')
    {
        currentState = STATE_MENU;
        glutPostRedisplay();
        return true;
    }
    return false;
}

// ============================================================================
// GAME OVER (TELA YOU DIED)
// ============================================================================
inline void processaTeclaGameOver(unsigned char key)
{
    if (key == 'm' || key == 'M')
    {
        currentState = STATE_MENU;
        youDied = false;
        tanque.vidaRestante = 5;
        tanque.vivo = true;
        glutPostRedisplay();
    }
}

#endif // TECLADO_ESTADOS_JOGO_H
