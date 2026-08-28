#ifndef INSIGNIA_BRASIL_H
#define INSIGNIA_BRASIL_H

#include <cmath>
#include "dependencias.h"
#include "faseJogo.h" // Para checar a faseAtual se precisar no futuro

// Insígnia do Avião (Mantida intacta)
inline void desenhaInsigniaBrasil2D(float larguraBloco = 1.0f) {
    glDisable(GL_LIGHTING);

    float metadeLargura = larguraBloco * 1.00f; 
    float metadeAltura  = larguraBloco * 0.65f; 
    
    glColor3f(0.9725f, 0.7647f, 0.0039f); 
    glBegin(GL_TRIANGLES);
        glVertex3f( 0.0f,  metadeAltura, 0.01f);
        glVertex3f(-metadeLargura, 0.0f, 0.01f);
        glVertex3f( metadeLargura, 0.0f, 0.01f);

        glVertex3f( 0.0f, -metadeAltura, 0.01f);
        glVertex3f(-metadeLargura, 0.0f, 0.01f);
        glVertex3f( metadeLargura, 0.0f, 0.01f);
    glEnd();

    float raioAzul = larguraBloco * 0.38f;
    glColor3f(0.10f, 0.15f, 0.50f); 
    glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, 0.0f, 0.02f);
        for (int i = 0; i <= 50; ++i) {
            float ang = i * (2.0f * M_PI / 50.0f);
            glVertex3f(raioAzul * std::cos(ang), raioAzul * std::sin(ang), 0.02f);
        }
    glEnd();
}

// NOVA INSÍGNIA EXCLUSIVA DO TANQUE
inline void desenhaInsigniaTanqueBrasil() {
    glDisable(GL_LIGHTING);

    // ================================================================
    // FUNDO SÓLIDO (Amarelo para conectar as esteiras e cobrir o vão)
    // ================================================================
    glColor3f(0.9725f, 0.7647f, 0.0039f); // O mesmo amarelo oficial do losango

    glBegin(GL_QUADS);
        glVertex3f(-0.5f, -1.0f, 0.005f);
        glVertex3f( 0.5f, -1.0f, 0.005f);
        glVertex3f( 0.5f,  1.0f, 0.005f);
        glVertex3f(-0.5f,  1.0f, 0.005f);
    glEnd();
    // ================================================================

    // 1. LOSANGO AMARELO EXPANDIDO (Toca as pontas externas das esteiras)
    float metadeLargura = 1.50f; // Largura total de 3 blocos
    float metadeAltura  = 1.00f; // Altura total de 2 blocos do corpo
    
    glColor3f(0.9725f, 0.7647f, 0.0039f); // Amarelo oficial
    glBegin(GL_TRIANGLES);
        // Triângulo Superior
        glVertex3f( 0.0f,  metadeAltura, 0.01f);
        glVertex3f(-metadeLargura, 0.0f, 0.01f);
        glVertex3f( metadeLargura, 0.0f, 0.01f);

        // Triângulo Inferior
        glVertex3f( 0.0f, -metadeAltura, 0.01f);
        glVertex3f(-metadeLargura, 0.0f, 0.01f);
        glVertex3f( metadeLargura, 0.0f, 0.01f);
    glEnd();

    // 2. GLOBO AZUL CENTRALIZADO (Raio proporcional ao losango)
    float raioAzul = 0.65f;
    glColor3f(0.10f, 0.15f, 0.50f); // Azul Marinho
    glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, 0.0f, 0.02f);
        for (int i = 0; i <= 60; ++i) {
            float ang = i * (2.0f * M_PI / 60.0f);
            glVertex3f(raioAzul * std::cos(ang), raioAzul * std::sin(ang), 0.02f);
        }
    glEnd();
}

#endif // INSIGNIA_BRASIL_H