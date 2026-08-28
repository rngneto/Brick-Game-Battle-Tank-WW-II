#ifndef GERENCIA_TECLADO_H
#define GERENCIA_TECLADO_H

#include "tecladoComum.h"
#include "tecladoEstadosJogo.h"
#include "tecladoGulag.h"
#include "tecladoSistema.h"
#include "tecladoMovimento.h"
#include "tecladoDisparo.h"
#include "tecladoCamera.h"

// ============================================================================
// VARIÁVEIS DE CONTROLE DE ENTRADA
// ============================================================================
bool espacoPressionadoGulag = false;
bool espacoPressionadoTanque = false;

// ============================================================================
// GERENCIAMENTO DE TECLADO PRINCIPAL (KEYBOARD)
// ============================================================================
inline void keyboard(unsigned char key, int x, int y)
{
    // ========================================================================
    // REGRA GLOBAL: 'm' ou 'M' sempre leva de volta ao Menu Inicial
    // ========================================================================
    if (key == 'm' || key == 'M')
    {
        currentState = STATE_MENU;
        
        // Se houver necessidade de resetar variáveis específicas ao voltar pro menu abruptamente:
        youDied = false;
        youWon = false;
        
        glutPostRedisplay();
        return; // Interrompe para não processar mais nada desta tecla
    }
    
    if (key == '/' || key == 47)
    {
        AlternarVisibilidadeWinamp();
        return;
    }

    // ========================================================================
    // COMANDOS GLOBAIS (ESC e fullscreen) - COLOCADOS NO TOPO PARA FUNCIONAR SEMPRE
    // ========================================================================
    if (processaComandosGlobais(key))
        return;

    // 1. Tela de debriefing / resumo
    if (currentState == STATE_DEBRIEFING_FASE1)
    {
        if (processaTeclaDebriefing(key))
            return;
    }

    // 2. Tela de vitória da fase 2
    if (currentState == STATE_VICTORY)
    {
        if (processaTeclaVitoria(key))
            return;
    }

    // 3. Minigame Gulag
    if (jogoNoGulag)
    {
        processaTecladoGulag(key);
        return;
    }

    // 4. Game over (tela You Died)
    if (youDied || tanque.vidaRestante <= 0)
    {
        processaTeclaGameOver(key);
        return;
    }

    // 5. Modo debug
    if (processaModoDebug(key))
        return;

    // 6. Controles de movimentação (WASD / Q/E / R)
    processaMovimentoTanque(key);

    // 7. Disparo de projéteis
    if (key == SPACE)
    {
        processaDisparoTanque();
    }

    // 8. Seleção de câmeras militares ('1' a '7')
    processaSelecaoCamera(key);
}

// ============================================================================
// LIBERAÇÃO DE TECLAS (KEYBOARD UP)
// ============================================================================
inline void keyboardUp(unsigned char key, int x, int y)
{
    if (key == SPACE)
    {
        espacoPressionadoGulag = false;
        espacoPressionadoTanque = false;
    }
}

// ============================================================================
// TECLAS ESPECIAIS (SPECIAL KEYS / SETAS / FUNÇÃO)
// ============================================================================
inline void specialKeys(int key, int x, int y)
{
    // A. Controles de setas no minigame Gulag
    if (jogoNoGulag)
    {
        processaSetasGulag(key);
        return;
    }

    // B. Controles gerais de tanque (F1-F3 e movimentação por setas)
    if (youDied == false)
    {
        processaControleTanqueSetas(key);
    }
}

#endif // GERENCIA_TECLADO_H