#ifndef FERRAMENTA_AGUA_H
#define FERRAMENTA_AGUA_H

#include <cmath>
#include "dependencias.h"
#include "ferramentasConstantes.h"

inline void desenhaAguaDesertStrike(float x, float y) {
    glPushMatrix();
        glTranslatef(x, y, Z_AGUA);
        glDisable(GL_LIGHTING);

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

        glColor3f(0.70f, 0.90f, 0.98f);
        glLineWidth(2.5f);
        glBegin(GL_LINE_STRIP);
            for (int i = 2; i <= 14; ++i) {
                float ang = i * (2.0f * M_PI / 32.0f);
                float rx = 6.8f + std::sin(i * 0.7f) * 1.2f;
                float ry = 4.8f + std::cos(i * 0.5f) * 0.9f;
                glVertex3f(rx * std::cos(ang), ry * std::sin(ang), 0.002f);
            }
        glEnd();
        glLineWidth(1.0f);

        glEnable(GL_LIGHTING);
    glPopMatrix();
}

#endif // FERRAMENTA_AGUA_H