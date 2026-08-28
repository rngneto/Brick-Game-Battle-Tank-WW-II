#ifndef FERRAMENTA_LAPIS_H
#define FERRAMENTA_LAPIS_H

#include <algorithm>
#include <cmath>
#include "caixaEnvolvente.h"
#include "dependencias.h"
#include "ferramentasConstantes.h"

inline void desenhaLapisTatico(float x, float y, float rot, bool eVermelho, CaixaEnvolvente* caixaOut = nullptr) {
    glPushMatrix();
        glTranslatef(x, y, Z_LAPIS);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);

        glEnable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);

        GLUquadric* quad = gluNewQuadric();
        gluQuadricNormals(quad, GLU_SMOOTH);

        glColor3f(0.70f, 0.70f, 0.72f);
        glPushMatrix();
            glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
            gluDisk(quad, 0.0, 0.15, 16, 1);
        glPopMatrix();
        
        gluCylinder(quad, 0.15, 0.15, 0.25f, 16, 1);

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.25f);
            if (eVermelho) glColor3f(0.45f, 0.08f, 0.08f);
            else           glColor3f(0.08f, 0.15f, 0.35f);
            gluCylinder(quad, 0.15, 0.15, 1.8f, 16, 1);
        glPopMatrix();

        glColor3f(0.85f, 0.85f, 0.88f);
        glPushMatrix();
            glTranslatef(0.0f, 0.15f, 0.35f);
            glLineWidth(2.5f);
            glDisable(GL_LIGHTING);
            glBegin(GL_LINE_STRIP);
                glVertex3f(0.0f, 0.02f, 0.0f);
                glVertex3f(0.0f, 0.08f, 0.1f);
                glVertex3f(0.0f, 0.08f, 0.9f);
                glVertex3f(0.0f, 0.02f, 1.0f);
            glEnd();
            glLineWidth(1.0f);
            glEnable(GL_LIGHTING);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 2.05f);
            glColor3f(0.80f, 0.80f, 0.82f);
            gluCylinder(quad, 0.155, 0.155, 0.12f, 16, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 2.17f);
            glColor3f(0.12f, 0.12f, 0.14f);
            gluCylinder(quad, 0.15, 0.13, 0.6f, 16, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 2.77f);
            glColor3f(0.85f, 0.85f, 0.88f);
            gluCylinder(quad, 0.13, 0.03, 0.35f, 16, 1);
            glTranslatef(0.0f, 0.0f, 0.35f);
            glColor3f(0.10f, 0.10f, 0.10f);
            glutSolidSphere(0.03, 8, 8);
        glPopMatrix();

        gluDeleteQuadric(quad);
    glPopMatrix();

    if (caixaOut != nullptr) {
        float rad = rot * 3.14159265f / 180.0f;
        float cosA = std::cos(rad);
        float sinA = std::sin(rad);

        float xMinLocal = 0.0f;
        float xMaxLocal = 3.12f;
        float yMinLocal = -0.15f;
        float yMaxLocal = 0.15f;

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
        caixaOut->minZ = 0.0f;
        caixaOut->maxZ = 0.8f;
    }
}

#endif // FERRAMENTA_LAPIS_H