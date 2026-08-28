#ifndef FERRAMENTA_LUPA_H
#define FERRAMENTA_LUPA_H

#include <cmath>
#include "cilindroEnvolvente.h"
#include "dependencias.h"
#include "ferramentasConstantes.h"

inline void desenhaLupaMilitar(float x, float y, float rot, CilindroEnvolvente* colisorOut = nullptr) {
    if (colisorOut != nullptr) {
        colisorOut->centroX = x;
        colisorOut->centroY = y;
        colisorOut->minZ = ALTURA_MIN_COLISAO;
        colisorOut->maxZ = ALTURA_MAX_COLISAO;
        colisorOut->raio = RAIO_COLISAO_LUPA;
    }

    glPushMatrix();
        glTranslatef(x, y, Z_LUPA);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);

        glEnable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);

        GLUquadric* quad = gluNewQuadric();
        gluQuadricNormals(quad, GLU_SMOOTH);

        // Cabo
        glPushMatrix();
            glTranslatef(0.0f, -2.4f, 0.0f);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

            glColor3f(0.35f, 0.35f, 0.38f);
            gluCylinder(quad, 0.32, 0.30, 0.4, 16, 1);

            glPushMatrix();
                glTranslatef(0.0f, 0.0f, 0.4f);
                glColor3f(0.12f, 0.12f, 0.14f);
                gluCylinder(quad, 0.28, 0.22, 3.4, 16, 1);

                glTranslatef(0.0f, 0.0f, 3.4f);
                gluDisk(quad, 0.0, 0.22, 16, 1);
            glPopMatrix();
        glPopMatrix();

        // Aro
        glColor3f(0.20f, 0.20f, 0.22f);
        glPushMatrix();
            glutSolidTorus(0.15, 2.25, 16, 40);
        glPopMatrix();

        glColor3f(0.40f, 0.40f, 0.45f);
        glPushMatrix();
            gluCylinder(quad, 2.12, 2.12, 0.16, 40, 1);
        glPopMatrix();

        // Lente de vidro
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);

        glColor4f(0.65f, 0.85f, 0.90f, 0.25f);
        glPushMatrix();
            gluDisk(quad, 0.0, 2.10, 40, 1);
        glPopMatrix();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        gluDeleteQuadric(quad);
    glPopMatrix();
}

#endif // FERRAMENTA_LUPA_H