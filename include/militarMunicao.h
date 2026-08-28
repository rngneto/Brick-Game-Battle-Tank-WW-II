#ifndef MILITAR_MUNICAO_H
#define MILITAR_MUNICAO_H

#include <algorithm>
#include <cmath>
#include "caixaEnvolvente.h"
#include "dependencias.h"
#include "militarConstantes.h"

inline void desenhaCapsulaMunicao(float x, float y, float rot, CaixaEnvolvente* caixaOut = nullptr) {
    glPushMatrix();
        glTranslatef(x, y, Z_MUNICAO);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);

        glDisable(GL_TEXTURE_2D);
        GLUquadric* quad = gluNewQuadric();

        // 1. TAMPA DA BASE / CULOTE FECHADO (Normal apontada para fora com rotação de 180°)
        glColor3f(0.75f, 0.58f, 0.15f);
        glPushMatrix();
            glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
            gluDisk(quad, 0.0, 0.42, 16, 1);
        glPopMatrix();

        gluCylinder(quad, 0.42, 0.42, 0.08, 16, 1);

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.08f);
            glColor3f(0.85f, 0.68f, 0.20f);
            gluDisk(quad, 0.0, 0.42, 16, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.08f);
            glColor3f(0.85f, 0.68f, 0.20f);
            gluCylinder(quad, 0.38, 0.38, 0.07, 16, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.16f);
            glColor3f(0.65f, 0.68f, 0.72f);
            gluDisk(quad, 0.0, 0.14, 12, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.15f);
            glColor3f(0.75f, 0.58f, 0.15f);
            gluCylinder(quad, 0.30, 0.30, 0.15, 16, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.30f);
            glColor3f(0.92f, 0.76f, 0.25f);
            gluCylinder(quad, 0.36, 0.36, 1.8, 16, 1);
            glTranslatef(0.0f, 0.0f, 1.8f);
            gluCylinder(quad, 0.36, 0.26, 0.4, 16, 1);
            glTranslatef(0.0f, 0.0f, 0.4f);
            gluCylinder(quad, 0.26, 0.26, 0.35, 16, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 2.85f);
            glColor3f(0.78f, 0.38f, 0.18f);
            gluCylinder(quad, 0.25, 0.24, 0.2, 16, 1);
            glTranslatef(0.0f, 0.0f, 0.2f);
            gluCylinder(quad, 0.24, 0.20, 0.3, 16, 1);
            glTranslatef(0.0f, 0.0f, 0.3f);
            gluCylinder(quad, 0.20, 0.12, 0.3, 16, 1);
            glTranslatef(0.0f, 0.0f, 0.3f);
            gluCylinder(quad, 0.12, 0.0, 0.3, 16, 1);
        glPopMatrix();

        gluDeleteQuadric(quad);
        glEnable(GL_LIGHTING);
    glPopMatrix();
    
    if (caixaOut != nullptr) {
        float rad = rot * 3.14159265f / 180.0f;
        float cosA = std::cos(rad);
        float sinA = std::sin(rad);

        float xMinLocal = 0.0f;
        float xMaxLocal = 3.35f; 
        float yMinLocal = -0.42f; 
        float yMaxLocal = 0.42f;

        float x1 = xMinLocal * cosA - yMinLocal * sinA;
        float y1 = xMinLocal * sinA + yMinLocal * cosA;

        float x2 = xMaxLocal * cosA - yMinLocal * sinA;
        float y2 = xMaxLocal * sinA + yMinLocal * cosA;

        float x3 = xMaxLocal * cosA - yMaxLocal * sinA;
        float y3 = xMaxLocal * sinA + yMaxLocal * cosA;

        float x4 = xMinLocal * cosA - yMaxLocal * sinA;
        float y4 = xMinLocal * sinA + yMaxLocal * cosA;

        caixaOut->minX = x + std::min({x1, x2, x3, x4});
        caixaOut->maxX = x + std::max({x1, x2, x3, x4});
        caixaOut->minY = y + std::min({y1, y2, y3, y4});
        caixaOut->maxY = y + std::max({y1, y2, y3, y4});
        caixaOut->minZ = ALTURA_MIN_CAIXA;
        caixaOut->maxZ = ALTURA_MAX_MUNICAO;
    }
}

#endif // MILITAR_MUNICAO_H