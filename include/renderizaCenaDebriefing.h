#ifndef RENDERIZA_CENA_DEBRIEFING_H
#define RENDERIZA_CENA_DEBRIEFING_H

#include "renderizaCenaGlobals.h"
#include "gerenciaAudio.h"

extern AudioManager audioManager;
inline bool muteDebriefingAplicado = false; // Garante que silencie só na entrada

inline void RenderDebriefing() {
    
    if (!muteDebriefingAplicado) {
        muteDebriefingAplicado = true;        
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

    // Cálculos de Vida e Medalhas
    float vidaMaxima = static_cast<float>(VIDA_INICIAL_JOGADOR);
    float porcentagemVida = (static_cast<float>(tanque.vidaRestante) / vidaMaxima) * 100.0f;

    if (porcentagemVida >= 100.0f) medalhasConquistadas = 3; 
    else if (porcentagemVida >= 50.0f) medalhasConquistadas = 2; 
    else if (porcentagemVida > 0.0f) medalhasConquistadas = 1; 
    else medalhasConquistadas = 0;

    // Fundo
    glBindTexture(GL_TEXTURE_2D, bgDebriefingTexture);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex2f(0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex2f(800.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex2f(800.0f, 800.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex2f(0.0f, 800.0f);
    glEnd();

    // Medalhas
    glBindTexture(GL_TEXTURE_2D, medalhaFebTexture);
    float slotLargura = 50.0f, slotAltura = 100.0f, yPosMedalha = 440.0f, centroX = 400.0f;
    if (medalhasConquistadas == 1) {
        float xPos = centroX - (slotLargura / 2.0f);
        glBegin(GL_QUADS); glTexCoord2f(0.0f, 0.0f); glVertex2f(xPos, yPosMedalha); glTexCoord2f(1.0f, 0.0f); glVertex2f(xPos + slotLargura, yPosMedalha); glTexCoord2f(1.0f, 1.0f); glVertex2f(xPos + slotLargura, yPosMedalha + slotAltura); glTexCoord2f(0.0f, 1.0f); glVertex2f(xPos, yPosMedalha + slotAltura); glEnd();
    } else if (medalhasConquistadas == 2) {
        for(int i = 0; i < 2; i++) {
            float xPos = centroX + (i == 0 ? -38.0f - slotLargura : 38.0f);
            glBegin(GL_QUADS); glTexCoord2f(0.0f, 0.0f); glVertex2f(xPos, yPosMedalha); glTexCoord2f(1.0f, 0.0f); glVertex2f(xPos + slotLargura, yPosMedalha); glTexCoord2f(1.0f, 1.0f); glVertex2f(xPos + slotLargura, yPosMedalha + slotAltura); glTexCoord2f(0.0f, 1.0f); glVertex2f(xPos, yPosMedalha + slotAltura); glEnd();
        }
    } else if (medalhasConquistadas >= 3) {
        for(int i = -1; i <= 1; i++) {
            float xPos = centroX + (i * 65.0f) - (slotLargura / 2.0f);
            glBegin(GL_QUADS); glTexCoord2f(0.0f, 0.0f); glVertex2f(xPos, yPosMedalha); glTexCoord2f(1.0f, 0.0f); glVertex2f(xPos + slotLargura, yPosMedalha); glTexCoord2f(1.0f, 1.0f); glVertex2f(xPos + slotLargura, yPosMedalha + slotAltura); glTexCoord2f(0.0f, 1.0f); glVertex2f(xPos, yPosMedalha + slotAltura); glEnd();
        }
    }
    glDisable(GL_TEXTURE_2D);

    // Textos
    auto desenhaTextoCentralizado = [](float y, const std::string& texto) {
        int larguraTexto = 0;
        for (char c : texto) larguraTexto += glutBitmapWidth(font_bitmap, c);
        glRasterPos2f(400.0f - (larguraTexto / 2.0f), y);
        for (char c : texto) glutBitmapCharacter(font_bitmap, c);
    };

    glColor3f(1.0f, 1.0f, 1.0f);
    if (faseAtual == 1) {
        desenhaTextoCentralizado(270.0f, "RELATORIO DE OPERACAO: FASE 1 VENCIDA");
        desenhaTextoCentralizado(190.0f, "Inimigos Inativados: Todos (Incluindo Tiger II)");
        desenhaTextoCentralizado(120.0f, "Pressione [ESPACO] para avancar para a Fase 2");
    } else if (faseAtual == 2) {
        desenhaTextoCentralizado(270.0f, "RELATORIO DE OPERACAO: FASE 2 VENCIDA");
        desenhaTextoCentralizado(190.0f, "Inimigos Inativados: Acampamento Destruido");
        desenhaTextoCentralizado(120.0f, "Pressione [ESPACO] para ver a Vitoria Final");
    }
    
    desenhaTextoCentralizado(230.0f, "Medalhas da FEB Conquistadas: " + std::to_string(medalhasConquistadas) + " / 3");
    int minutos = static_cast<int>(tempoDeJogoSegundos) / 60;
    int segundos = static_cast<int>(tempoDeJogoSegundos) % 60;
    char bufferTempo[64];
    std::sprintf(bufferTempo, "Tempo de Operacao: %02d:%02d", minutos, segundos);
    desenhaTextoCentralizado(155.0f, std::string(bufferTempo));

    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}
#endif // RENDERIZA_CENA_DEBRIEFING_H