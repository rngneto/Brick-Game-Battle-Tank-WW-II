#ifndef RENDERIZA_TELA_VITORIA_H
#define RENDERIZA_TELA_VITORIA_H

#include "dependencias.h"
#include "gameState.h"
#include "gerenciaAudio.h" 
#include "MenuUI.h"        
#include <chrono>

extern GLuint bgVitoriaTexture;
extern AudioManager audioManager;
extern GameState currentState;
extern void ResetGame();
extern MenuUI menuUI; 
extern bool muteDebriefingAplicado;

inline std::chrono::steady_clock::time_point tempoInicioVitoria;
inline bool vitoriaIniciada = false;

inline void renderizaTelaVitoria() {
    // ========================================================================
    // ANTI-GHOSTING (Obriga o jogador a SOLTAR e APERTAR o espaço de novo)
    // ========================================================================
    bool espacoAtual = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;
    static bool espacoAnteriorVitoria = true; // Começa como true pra bloquear aperto contínuo!
    bool apertouEspaco = (espacoAtual && !espacoAnteriorVitoria);
    espacoAnteriorVitoria = espacoAtual;

    if (!vitoriaIniciada) {
        vitoriaIniciada = true;
        muteDebriefingAplicado = false; // Reseta para quando jogar de novo
        tempoInicioVitoria = std::chrono::steady_clock::now();     

        audioManager.playAudio(TRACK10);
    }

    auto agora = std::chrono::steady_clock::now();
    float tempoDecorrido = std::chrono::duration<float>(agora - tempoInicioVitoria).count();

    if (tempoDecorrido >= 291.0f || apertouEspaco)
    {
        vitoriaIniciada = false;
        audioManager.stopAudio(TRACK10); 
        ResetGame();
        
        currentState = STATE_CREDITOS;
        
        audioManager.playAudio(TRACK11);
        menuUI.tempoInicioCreditos = std::chrono::steady_clock::now();
        return; 
    }

    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    int ladoQuadrado = (w < h) ? w : h;
    int margemX = (w - ladoQuadrado) / 2;
    int margemY = (h - ladoQuadrado) / 2;
    glViewport(margemX, margemY, ladoQuadrado, ladoQuadrado);
    
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 800.0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, bgVitoriaTexture);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex2f(0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex2f(800.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex2f(800.0f, 800.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex2f(0.0f, 800.0f);
    glEnd();

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}
#endif // RENDERIZA_TELA_VITORIA_H