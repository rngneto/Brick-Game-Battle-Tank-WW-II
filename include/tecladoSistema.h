#ifndef TECLADO_SISTEMA_H
#define TECLADO_SISTEMA_H

#include "tecladoComum.h"
#include "winampJanela.h"

// ============================================================================
// FULLSCREEN
// ============================================================================
inline void toggleFullscreen()
{
    if (isFullscreen)
    {
        // VOLTANDO PARA O MODO JANELA:
        glutReshapeWindow(windowWidth, windowHeight);
        glutPositionWindow(windowPosX, windowPosY);
        isFullscreen = 0;

        // Mostra o Winamp novamente ao voltar para o modo janela
        if (hWinampDlg)
        {
            ShowWindow(hWinampDlg, SW_SHOW);
        }
    }
    else
    {
        // ENTRANDO EM TELA CHEIA:
        windowWidth = glutGet(GLUT_WINDOW_WIDTH);
        windowHeight = glutGet(GLUT_WINDOW_HEIGHT);
        windowPosX = glutGet(GLUT_WINDOW_X);
        windowPosY = glutGet(GLUT_WINDOW_Y);
        glutFullScreen();
        isFullscreen = 1;

        // Esconde o Winamp completamente para não atrapalhar o jogo
        if (hWinampDlg)
        {
            ShowWindow(hWinampDlg, SW_HIDE);
        }
    }
}

// ============================================================================
// COMANDOS GLOBAIS (ESC E FULLSCREEN)
// ============================================================================
inline bool processaComandosGlobais(unsigned char key)
{
    if (key == 27)
    {
        exit(0); // Fecha o jogo imediatamente em qualquer estado
    }
    else if (key == 'f' || key == 'F')
    {
        toggleFullscreen();
        return true;
    }
    return false;
}

// ============================================================================
// MODO DEBUG
// ============================================================================
inline bool processaModoDebug(unsigned char key)
{
    if (key == '*')
    {
        bool novoEstado = !exibeWireframeColisao;
        exibeWireframeColisao = novoEstado;
        exibeWireframeBordas = novoEstado;
        exibeEsferasDepuracao = novoEstado;

        std::cout << "Debug Geral (Esferas, Cilindros, Caixas e Bordas): "
                  << (novoEstado ? "ATIVADO" : "DESATIVADO") << std::endl;

        glutPostRedisplay();
        return true;
    }
    return false;
}

// ============================================================================
// TRILHAS DE ÁUDIO DINÂMICAS
// ============================================================================
inline void gerenciarAudioTecla(unsigned char key, unsigned char upperKey, AudioEvent trackAlvo)
{
    if (audioManager.getCurrentTrack() == trackAlvo)
    {
        audioManager.stopMusic();
    }
    else
    {
        audioManager.playBackgroundMusic(trackAlvo);
    }
}

#endif // TECLADO_SISTEMA_H
