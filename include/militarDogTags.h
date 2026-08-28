#ifndef MILITAR_DOG_TAGS_H
#define MILITAR_DOG_TAGS_H

#include <algorithm>
#include <cmath>
#include "caixaEnvolvente.h"
#include "dependencias.h"
#include "militarConstantes.h"

inline void desenhaDogTags(float x, float y, float rot, CaixaEnvolvente* caixaOut = nullptr) {
    glPushMatrix();
        glTranslatef(x, y, Z_DOG_TAGS);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);

        glDisable(GL_LIGHTING);

        glColor3f(0.88f, 0.88f, 0.92f);
        for (int i = 0; i <= 20; ++i) {
            float ang = i * (3.14159265f / 18.0f);
            float cx = - (std::sin(ang) * 1.8f);
            float cy = 0.90f - (1.0f - std::cos(ang)) * 1.2f;
            
            glPushMatrix();
                glTranslatef(cx, cy, 0.04f);
                glutSolidSphere(0.09, 8, 8);
            glPopMatrix();
        }

        auto desenhaPlaquetaReal = [](float rAco, float gAco, float bAco) {
            glColor3f(0.10f, 0.10f, 0.12f);
            glBegin(GL_POLYGON);
                glVertex3f(-0.85f, -1.30f, 0.01f);
                glVertex3f( 0.85f, -1.30f, 0.01f);
                glVertex3f( 1.00f, -1.15f, 0.01f);
                glVertex3f( 1.00f,  1.15f, 0.01f);
                glVertex3f( 0.85f,  1.30f, 0.01f);
                glVertex3f(-0.85f,  1.30f, 0.01f);
                glVertex3f(-1.00f,  1.15f, 0.01f);
                glVertex3f(-1.00f, -1.15f, 0.01f);
            glEnd();

            glColor3f(rAco, gAco, bAco);
            glBegin(GL_POLYGON);
                glVertex3f(-0.75f, -1.20f, 0.02f);
                glVertex3f( 0.75f, -1.20f, 0.02f);
                glVertex3f( 0.90f, -1.05f, 0.02f);
                glVertex3f( 0.90f,  1.05f, 0.02f);
                glVertex3f( 0.75f,  1.20f, 0.02f);
                glVertex3f(-0.75f,  1.20f, 0.02f);
                glVertex3f(-0.90f,  1.05f, 0.02f);
                glVertex3f(-0.90f, -1.05f, 0.02f);
            glEnd();

            glColor3f(0.10f, 0.10f, 0.12f);
            glPushMatrix();
                glTranslatef(0.0f, 0.90f, 0.025f);
                glBegin(GL_TRIANGLE_FAN);
                    glVertex3f(0.0f, 0.0f, 0.0f);
                    for (int i = 0; i <= 16; ++i) {
                        float a = i * (2.0f * 3.14159265f / 16.0f);
                        glVertex3f(0.16f * std::cos(a), 0.16f * std::sin(a), 0.0f);
                    }
                glEnd();
            glPopMatrix();

            glColor3f(0.40f, 0.40f, 0.45f);
            glLineWidth(2.0f);
            glBegin(GL_LINES);
                glVertex3f(-0.55f,  0.45f, 0.025f); glVertex3f(0.55f,  0.45f, 0.025f);
                glVertex3f(-0.55f,  0.15f, 0.025f); glVertex3f(0.35f,  0.15f, 0.025f);
                glVertex3f(-0.55f, -0.15f, 0.025f); glVertex3f(0.50f, -0.15f, 0.025f);
                glVertex3f(-0.55f, -0.45f, 0.025f); glVertex3f(0.20f, -0.45f, 0.025f);
            glEnd();
            glLineWidth(1.0f);
        };

        desenhaPlaquetaReal(0.85f, 0.85f, 0.88f);

        glPushMatrix();
            glTranslatef(0.6f, -0.4f, 0.03f);
            glRotatef(-30.0f, 0.0f, 0.0f, 1.0f);
            desenhaPlaquetaReal(0.78f, 0.78f, 0.82f);
        glPopMatrix();

        glEnable(GL_LIGHTING);
    glPopMatrix();

    if (caixaOut != nullptr) {
        float rad = rot * 3.14159265f / 180.0f;
        float cosA = std::cos(rad);
        float sinA = std::sin(rad);

        float xMinLocal = -1.2f;
        float xMaxLocal =  1.5f;
        float yMinLocal = -1.0f;
        float yMaxLocal =  1.0f;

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
        caixaOut->maxZ = ALTURA_MAX_DOG_TAGS;
    }
}

#endif // MILITAR_DOG_TAGS_H