#ifndef DESENHA_MIRA_H
#define DESENHA_MIRA_H

#include <cmath>
#include "dependencias.h"

inline void desenhaMiraTanque(int windowWidth, int windowHeight) {
    // Salva o estado atual do OpenGL para não quebrar o 3D depois
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT | GL_LINE_BIT | GL_POINT_BIT);
    
    // Disativa luzes e profundidade para desenhar "chapado" na tela (HUD)
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_FOG);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Entra no modo 2D (Ortogonal)
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, windowWidth, 0, windowHeight, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // ==========================================================
    // CORES DA MIRA (Verde Fósforo Tático)
    // ==========================================================
    glColor4f(0.2f, 1.0f, 0.3f, 0.85f);

    float cx = windowWidth / 2.0f;
    float cy = (windowHeight / 2.0f) - 60.0f;
    float gap = 20.0f;  // Espaço vazio no centro
    float len = 50.0f;  // Tamanho base das linhas

    glLineWidth(2.0f);
    
    // 1. Cruz principal (Agora simétrica em cima e embaixo)
    glBegin(GL_LINES);
        // Linha Esquerda
        glVertex2f(cx - gap - len, cy);
        glVertex2f(cx - gap, cy);
        // Linha Direita
        glVertex2f(cx + gap, cy);
        glVertex2f(cx + gap + len, cy);
        // Linha Superior
        glVertex2f(cx, cy + gap);
        glVertex2f(cx, cy + gap + len * 0.7f);
        
        // Linha Inferior (Espelhada exatamente como a superior, sem alterar a altura do canhão)
        glVertex2f(cx, cy - gap);
        glVertex2f(cx, cy - gap - len * 0.7f);
    glEnd();

    // 2. Ponto Central (Red Dot style)
    glPointSize(4.0f);
    glBegin(GL_POINTS);
        glVertex2f(cx, cy);
    glEnd();

    // 3. Arcos Laterais (Simulando a lente da escotilha)
    float radius = 55.0f;
    
    // Arco Direito
    glBegin(GL_LINE_STRIP); 
    for(int i = -40; i <= 40; i += 5) {
        float rad = i * 3.14159265f / 180.0f;
        glVertex2f(cx + cos(rad) * radius, cy + sin(rad) * radius);
    }
    glEnd();

    // Arco Esquerdo
    glBegin(GL_LINE_STRIP); 
    for(int i = 140; i <= 220; i += 5) {
        float rad = i * 3.14159265f / 180.0f;
        glVertex2f(cx + cos(rad) * radius, cy + sin(rad) * radius);
    }
    glEnd();

    // Restaura as matrizes para o 3D
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glPopAttrib();
}

#endif // DESENHA_MIRA_H