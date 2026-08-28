#ifndef FERRAMENTA_BUSSOLA_H
#define FERRAMENTA_BUSSOLA_H

#include <cmath>
#include "cilindroEnvolvente.h"
#include "dependencias.h"
#include "ferramentasConstantes.h"

inline void desenhaBussolaMilitar(float x, float y, float rot, CilindroEnvolvente* colisorOut = nullptr) {
    if (colisorOut != nullptr) {
        colisorOut->centroX = x;
        colisorOut->centroY = y;
        colisorOut->minZ = ALTURA_MIN_COLISAO;
        colisorOut->maxZ = ALTURA_MAX_COLISAO;
        colisorOut->raio = RAIO_COLISAO_BUSSOLA;
    }

    glPushMatrix();
        glTranslatef(x, y, Z_BUSSOLA);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);

        glEnable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);

        GLUquadric* quad = gluNewQuadric();
        gluQuadricNormals(quad, GLU_SMOOTH);

        // Carcaça externa
        glColor3f(0.12f, 0.13f, 0.15f);
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, -0.3f);
            gluDisk(quad, 0.0, 1.85, 32, 1);
            gluCylinder(quad, 1.85, 1.85, 0.35, 32, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.05f);
            gluDisk(quad, 1.60, 1.85, 32, 1);
        glPopMatrix();

        // Mostrador interno
        glColor3f(0.92f, 0.91f, 0.88f);
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, -0.25f);
            gluDisk(quad, 0.0, 1.60, 32, 1);
        glPopMatrix();

        glColor3f(0.20f, 0.20f, 0.22f);
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, -0.25f);
            gluCylinder(quad, 1.60, 1.60, 0.30, 32, 1);
        glPopMatrix();

        // Graduação
        glDisable(GL_LIGHTING);
        glColor3f(0.15f, 0.15f, 0.18f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
            for (int i = 0; i < 16; ++i) {
                float ang = i * (2.0f * M_PI / 16.0f);
                float r1 = (i % 4 == 0) ? 1.10f : 1.30f;
                glVertex3f(r1 * std::cos(ang), r1 * std::sin(ang), -0.24f);
                glVertex3f(1.45f * std::cos(ang), 1.45f * std::sin(ang), -0.24f);
            }
        glEnd();
        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);

        // Agulha magnética
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, -0.15f);

            glColor3f(0.85f, 0.12f, 0.12f);
            glBegin(GL_TRIANGLES);
                glNormal3f(0.0f, 0.5f, 0.8f);
                glVertex3f( 0.0f,  1.10f,  0.0f);
                glVertex3f(-0.18f, 0.0f,   0.06f);
                glVertex3f( 0.22f, 0.0f,   0.06f);

                glNormal3f(0.0f, 0.0f, -1.0f);
                glVertex3f( 0.0f,  1.10f,  0.0f);
                glVertex3f( 0.22f, 0.0f,  -0.02f);
                glVertex3f(-0.18f, 0.0f,  -0.02f);
            glEnd();

            glColor3f(0.20f, 0.22f, 0.25f);
            glBegin(GL_TRIANGLES);
                glNormal3f(0.0f, -0.5f, 0.8f);
                glVertex3f( 0.0f, -1.10f,  0.0f);
                glVertex3f( 0.22f, 0.0f,   0.06f);
                glVertex3f(-0.18f, 0.0f,   0.06f);

                glNormal3f(0.0f, 0.0f, -1.0f);
                glVertex3f( 0.0f, -1.10f,  0.0f);
                glVertex3f(-0.18f, 0.0f,  -0.02f);
                glVertex3f( 0.22f, 0.0f,  -0.02f);
            glEnd();

            glColor3f(0.80f, 0.80f, 0.85f);
            gluDisk(quad, 0.0, 0.15, 12, 1);
            gluCylinder(quad, 0.15, 0.15, 0.10, 12, 1);
        glPopMatrix();

        // Vidro protetor
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);

        glColor4f(0.90f, 0.95f, 1.0f, 0.30f);
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.05f);
            gluDisk(quad, 0.0, 1.60, 30, 1);
        glPopMatrix();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        gluDeleteQuadric(quad);
    glPopMatrix();
}

#endif // FERRAMENTA_BUSSOLA_H