#ifndef TECLADO_GULAG_H
#define TECLADO_GULAG_H

#include "tecladoComum.h"
#include "gulagMinigame.h" // Importa a função unificada sairDoGulagFase2()

// ============================================================================
// MINIGAME GULAG (TECLADO NORMAL)
// ============================================================================
inline void processaTecladoGulag(unsigned char key)
{
    if (key == 'a' || key == 'A')
    {
        posXJogadorGulag -= 1.0f;
        if (posXJogadorGulag < -10.0f)
            posXJogadorGulag = -10.0f;
        glutPostRedisplay();
    }
    else if (key == 'd' || key == 'D')
    {
        posXJogadorGulag += 1.0f;
        if (posXJogadorGulag > 10.0f)
            posXJogadorGulag = 10.0f;
        glutPostRedisplay();
    }
    else if (key == SPACE)
    {
        if (!espacoPressionadoGulag)
        {
            espacoPressionadoGulag = true;

            TiroGulag novoTiro;
            novoTiro.x = posXJogadorGulag;
            novoTiro.y = -9.5f;
            novoTiro.ativo = true;
            novoTiro.doJogador = true;
            tirosGulag.push_back(novoTiro);

            glutPostRedisplay();
        }
    }
    else if (key == 'm' || key == 'M')
    {
        // Reutiliza exatamente a mesma lógica segura de saída
        sairDoGulagFase2();
        glutPostRedisplay();
    }
}

// ============================================================================
// MINIGAME GULAG (SETAS / SPECIAL KEYS)
// ============================================================================
inline void processaSetasGulag(int key)
{
    if (key == GLUT_KEY_LEFT)
    {
        posXJogadorGulag -= 1.0f;
        if (posXJogadorGulag < -10.0f)
            posXJogadorGulag = -10.0f;
        glutPostRedisplay();
    }
    else if (key == GLUT_KEY_RIGHT)
    {
        posXJogadorGulag += 1.0f;
        if (posXJogadorGulag > 10.0f)
            posXJogadorGulag = 10.0f;
        glutPostRedisplay();
    }
}

#endif // TECLADO_GULAG_H