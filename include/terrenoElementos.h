#ifndef TERRENO_ELEMENTOS_H
#define TERRENO_ELEMENTOS_H

#include <cmath>
#include "dependencias.h"
#include "desenhaCampo.h"
#include "terrenoConstantes.h"
#include "terrenoTextura.h"

// =======================================================
// AJUSTES FINOS DA PISTA (Deixe zerado, altere só para sintonia)
// =======================================================
const float AJUSTE_FINO_X = 0.0f; 
const float AJUSTE_FINO_Y = 0.0f;   
const float AJUSTE_FINO_ESCALA = 1.0f; 

inline void desenhaTerrenoLama(float raioX, float raioY) {
    if (!texturaTerrenoExteriorCarregada) geraTexturaLamaQueimada();

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, idTexturaLamaQueimada);
    glColor3f(1.0f, 1.0f, 1.0f);

    int segs = 96;
    float repeticoesX = raioX / 6.0f;
    float repeticoesY = raioY / 6.0f;

    glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(repeticoesX, repeticoesY);
        glVertex3f(0.0f, 0.0f, Z_PLANO_LAMA);
        for (int i = 0; i <= segs; ++i) {
            float ang = (float)i / segs * 2.0f * (float)M_PI;
            float cosA = std::cos(ang), sinA = std::sin(ang);
            float x = raioX * cosA;
            float y = raioY * sinA;
            glTexCoord2f(repeticoesX * (1.0f + cosA), repeticoesY * (1.0f + sinA));
            glVertex3f(x, y, Z_PLANO_LAMA);
        }
    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

inline void desenhaEstradaAcesso(float centroX, float yInicio, float yFim, float largura) {
    // 1. Valores base (130 e -100) já somados nas coordenadas + o Ajuste Fino
    float xAjustado = centroX + 130.0f + AJUSTE_FINO_X; 
    float yInicioAjustado = yInicio - 100.0f + AJUSTE_FINO_Y;
    
    // 2. Comprimento já cravado em 1.5x + o Ajuste Fino
    float comprimentoBase = yFim - yInicio;
    float comprimentoAjustado = comprimentoBase * 1.5f * AJUSTE_FINO_ESCALA;
    float yFimAjustado = yInicioAjustado + comprimentoAjustado;

    // CORRIGIDO: Voltei para 0.5f para a pista colar nos holofotes novamente
    float meiaLargura = largura * 0.5f;

    // Asfalto padrão aviação
    glColor3f(0.12f, 0.12f, 0.12f);
    glBegin(GL_QUADS);
        glVertex3f(xAjustado - meiaLargura, yInicioAjustado, Z_ESTRADA);
        glVertex3f(xAjustado + meiaLargura, yInicioAjustado, Z_ESTRADA);
        glVertex3f(xAjustado + meiaLargura, yFimAjustado, Z_ESTRADA);
        glVertex3f(xAjustado - meiaLargura, yFimAjustado, Z_ESTRADA);
    glEnd();

    glDisable(GL_LIGHTING);
    
    // Faixa central tracejada
    glColor3f(0.85f, 0.85f, 0.85f);
    int numTracos = (int)(comprimentoAjustado / 4.0f);
    float dyTraco = comprimentoAjustado / (float)numTracos;

    glBegin(GL_QUADS);
    for (int i = 0; i < numTracos; i += 2) {
        float y0 = yInicioAjustado + i * dyTraco;
        float y1 = y0 + dyTraco * 0.75f;
        glVertex3f(xAjustado - 0.25f, y0, Z_ESTRADA + 0.002f);
        glVertex3f(xAjustado + 0.25f, y0, Z_ESTRADA + 0.002f);
        glVertex3f(xAjustado + 0.25f, y1, Z_ESTRADA + 0.002f);
        glVertex3f(xAjustado - 0.25f, y1, Z_ESTRADA + 0.002f);
    }
    glEnd();

    // Linhas laterais contínuas
    glColor3f(0.7f, 0.7f, 0.7f);
    float margemLinha = 0.5f;
    float espessuraLinha = 0.25f;
    glBegin(GL_QUADS);
        // Linha Esquerda
        glVertex3f(xAjustado - meiaLargura + margemLinha, yInicioAjustado, Z_ESTRADA + 0.002f);
        glVertex3f(xAjustado - meiaLargura + margemLinha + espessuraLinha, yInicioAjustado, Z_ESTRADA + 0.002f);
        glVertex3f(xAjustado - meiaLargura + margemLinha + espessuraLinha, yFimAjustado, Z_ESTRADA + 0.002f);
        glVertex3f(xAjustado - meiaLargura + margemLinha, yFimAjustado, Z_ESTRADA + 0.002f);
        
        // Linha Direita
        glVertex3f(xAjustado + meiaLargura - margemLinha - espessuraLinha, yInicioAjustado, Z_ESTRADA + 0.002f);
        glVertex3f(xAjustado + meiaLargura - margemLinha, yInicioAjustado, Z_ESTRADA + 0.002f);
        glVertex3f(xAjustado + meiaLargura - margemLinha, yFimAjustado, Z_ESTRADA + 0.002f);
        glVertex3f(xAjustado + meiaLargura - margemLinha - espessuraLinha, yFimAjustado, Z_ESTRADA + 0.002f);
    glEnd();

    glEnable(GL_LIGHTING);
}

inline void desenhaPosteHolofoteExterior(float x, float y, float alturaPoste, bool comConeLuz) {
    GLUquadric* quadrica = gluNewQuadric();
    gluQuadricNormals(quadrica, GLU_SMOOTH);

    glColor3f(0.12f, 0.12f, 0.12f);

    glPushMatrix();
    
    // Os holofotes recebem os exatos 130x e -100y para estarem amarrados à pista
    glTranslatef(x + 130.0f + AJUSTE_FINO_X, y - 100.0f + AJUSTE_FINO_Y, 0.0f);
    
    float alturaBaseChao = 0.15f;
    gluCylinder(quadrica, 0.18f, 0.18f, alturaBaseChao, 8, 1);

    glTranslatef(0.0f, 0.0f, alturaBaseChao);
    glRotatef(60.0f, 1.0f, 0.0f, 0.0f); 

    glColor3f(0.10f, 0.10f, 0.10f);
    gluCylinder(quadrica, 0.22f, 0.30f, 0.25f, 8, 3);

    glTranslatef(0.0f, 0.0f, 0.25f);
    glDisable(GL_LIGHTING);
    glColor3f(0.95f, 0.90f, 0.70f);
    gluDisk(quadrica, 0.0, 0.28f, 10, 1);

    if (comConeLuz) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);

        int segs = 16;
        float raioConeFinal = 3.2f;
        float compCone = 5.0f;

        glBegin(GL_TRIANGLE_FAN);
            glColor4f(0.95f, 0.90f, 0.70f, 0.25f);
            glVertex3f(0.0f, 0.0f, 0.0f);
            glColor4f(0.95f, 0.90f, 0.70f, 0.0f);
            for (int i = 0; i <= segs; ++i) {
                float ang = (float)i / segs * 2.0f * (float)M_PI;
                glVertex3f(std::cos(ang) * raioConeFinal, std::sin(ang) * raioConeFinal, compCone);
            }
        glEnd();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }

    glEnable(GL_LIGHTING);
    glPopMatrix();
    gluDeleteQuadric(quadrica);
}

#endif // TERRENO_ELEMENTOS_H