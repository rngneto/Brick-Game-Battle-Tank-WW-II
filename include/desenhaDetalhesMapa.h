#ifndef MELHORIAS_VISUAIS_H
#define MELHORIAS_VISUAIS_H

#include <cmath>
#include "dependencias.h"

inline float tempoAnimacaoMesa = 0.0f;

// =============================================================================
// 1. SOMBRAS DE CONTATO FAKE AO
// =============================================================================
inline void desenhaSombraContato(float x, float y, float raioX, float raioY, float rot, float opacidade = 0.55f) {
    glPushMatrix();
        glTranslatef(x, y, 0.015f);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDisable(GL_LIGHTING);

        glBegin(GL_TRIANGLE_FAN);
            glColor4f(0.0f, 0.0f, 0.0f, opacidade);
            glVertex3f(0.0f, 0.0f, 0.0f);

            glColor4f(0.0f, 0.0f, 0.0f, 0.0f);
            for (int i = 0; i <= 24; ++i) {
                float ang = i * (2.0f * M_PI / 24.0f);
                glVertex3f(raioX * std::cos(ang), raioY * std::sin(ang), 0.0f);
            }
        glEnd();

        glEnable(GL_LIGHTING);
        glDisable(GL_BLEND);
    glPopMatrix();
}

/*
// =============================================================================
// 2. EFEITO DE ÁGUA ANIMADA COM MAIOR ALCANCE E VISIBILIDADE
// =============================================================================
inline void desenhaAguaAnimada(float x, float y) {
    glPushMatrix();
        glTranslatef(x, y, 0.02f);
        glDisable(GL_LIGHTING);

        // Sombra de fundo do lago
        desenhaSombraContato(0.0f, 0.0f, 7.2f, 5.0f, 0.0f, 0.35f);

        // Tempo do sistema em segundos
        float tempoSegundos = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;

        // Amplitude do movimento aumentada de 0.06f para 0.22f (alcance muito mais visível!)
        float pulsacao = std::sin(tempoSegundos * 1.5f) * 0.22f; 

        // A) Lago Principal (Azul Escuro / Fundo do Golfo)
        glColor3f(0.05f, 0.45f, 0.58f);
        glBegin(GL_TRIANGLE_FAN);
            glVertex3f(0.0f, 0.0f, 0.001f);
            for (int i = 0; i <= 32; ++i) {
                float ang = i * (2.0f * M_PI / 32.0f);
                float rx = 6.5f + std::sin(i * 0.7f) * 1.2f;
                float ry = 4.5f + std::cos(i * 0.5f) * 0.9f;
                glVertex3f(rx * std::cos(ang), ry * std::sin(ang), 0.001f);
            }
        glEnd();

        // B) Camada Azul Clara Interna (Com alcance maior cobrindo mais área)
        glColor3f(0.12f, 0.60f, 0.78f);
        glBegin(GL_TRIANGLE_FAN);
            glVertex3f(0.0f, 0.0f, 0.0015f);
            for (int i = 0; i <= 32; ++i) {
                float ang = i * (2.0f * M_PI / 32.0f);
                float rx = (6.0f + pulsacao) + std::sin(i * 0.7f) * 1.1f;
                float ry = (4.1f + pulsacao) + std::cos(i * 0.5f) * 0.85f;
                glVertex3f(rx * std::cos(ang), ry * std::sin(ang), 0.0015f);
            }
        glEnd();

        // C) Marola de Espuma Branca (Espessura aumentada para glLineWidth 3.5f)
        glColor3f(0.85f, 0.95f, 1.0f);
        glLineWidth(3.5f); // Linha bem mais grossa e perceptível!
        glBegin(GL_LINE_STRIP);
            for (int i = 1; i <= 16; ++i) { // Abrange um trecho maior da margem
                float ang = i * (2.0f * M_PI / 32.0f);
                float rx = (6.6f + pulsacao) + std::sin(i * 0.7f) * 1.2f;
                float ry = (4.6f + pulsacao) + std::cos(i * 0.5f) * 0.9f;
                glVertex3f(rx * std::cos(ang), ry * std::sin(ang), 0.002f);
            }
        glEnd();
        glLineWidth(1.0f);

        glEnable(GL_LIGHTING);
    glPopMatrix();
}
*/

// =============================================================================
// FUNÇÃO MESTRA DE MELHORIAS GRÁFICAS (SOMBRAS + ANIMAÇÃO)
// =============================================================================
inline void aplicarMelhoriasESombrasMesa() {
    // Sombras dos objetos
    desenhaSombraContato(-19.0f, 22.0f, 2.6f, 2.6f, -40.0f, 0.50f); // Lupa
    desenhaSombraContato( 20.0f, 22.0f, 2.0f, 2.0f,   0.0f, 0.45f); // Bússola
   
    // Sombras das Munições
    desenhaSombraContato(-20.0f, 18.0f, 2.8f, 0.7f,  35.0f, 0.50f);
    desenhaSombraContato(-18.0f, 16.0f, 2.8f, 0.7f,  60.0f, 0.50f);
    desenhaSombraContato( 21.0f, -12.0f, 2.8f, 0.7f, -25.0f, 0.50f);
    desenhaSombraContato( 23.0f, -10.0f, 2.8f, 0.7f, -10.0f, 0.50f);

    // Efeito de água
    //desenhaAguaAnimada(-36.0f, -5.0f);
}

#endif // MELHORIAS_VISUAIS_H