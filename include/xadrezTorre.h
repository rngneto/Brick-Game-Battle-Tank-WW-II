#ifndef XADREZ_TORRE_H
#define XADREZ_TORRE_H

#include "cilindroEnvolvente.h"
#include "dependencias.h"
#include "xadrezAuxiliares.h"
#include "xadrezConstantes.h"

inline void desenhaTorreXadrez(float x, float y, float rot, bool eBranco = true, CilindroEnvolvente* colisorOut = nullptr) {
    float posXReal = x * ESCALA_PECAS_XADREZ;
    float posYReal = y * ESCALA_PECAS_XADREZ;

    glPushMatrix();
        glTranslatef(x, y, 0.0f);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);

        glDisable(GL_TEXTURE_2D);
        GLUquadric* quad = gluNewQuadric();
        gluQuadricNormals(quad, GLU_SMOOTH);

        float corR, corG, corB, vincoR, vincoG, vincoB;
        if (eBranco) {
            corR = 0.88f; corG = 0.85f; corB = 0.78f;
            vincoR = 0.55f; vincoG = 0.52f; vincoB = 0.46f;
        } else {
            corR = 0.18f; corG = 0.18f; corB = 0.22f;
            vincoR = 0.40f; vincoG = 0.40f; vincoB = 0.48f;
        }
        glColor3f(corR, corG, corB);

        gluDisk(quad, 0.0, 0.50, 24, 1);
        gluCylinder(quad, 0.50, 0.44, 0.12, 24, 1);

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.12f);
            gluCylinder(quad, 0.44, 0.38, 0.10, 24, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.22f);
            gluCylinder(quad, 0.38, 0.32, 0.90, 24, 1);
        glPopMatrix();

        desenhaFiadasTijolos(0.38f, 0.32f, 0.22f, 1.12f, 6, 14, vincoR, vincoG, vincoB);

        for (int i = 0; i < 4; i++) {
            glPushMatrix();
                glRotatef(i * 90.0f, 0.0f, 0.0f, 1.0f);

                glColor3f(corR * 1.06f, corG * 1.06f, corB * 1.06f);
                glBegin(GL_QUADS);
                    glNormal3f(0.0f, 1.0f, 0.0f);
                    glVertex3f(-0.065f, 0.345f, 0.53f);
                    glVertex3f( 0.065f, 0.345f, 0.53f);
                    glVertex3f( 0.065f, 0.345f, 0.81f);
                    glVertex3f(-0.065f, 0.345f, 0.81f);
                glEnd();

                glColor3f(0.05f, 0.05f, 0.07f);
                glBegin(GL_QUADS);
                    glNormal3f(0.0f, 1.0f, 0.0f);
                    glVertex3f(-0.05f, 0.34f, 0.55f);
                    glVertex3f( 0.05f, 0.34f, 0.55f);
                    glVertex3f( 0.05f, 0.34f, 0.74f);
                    glVertex3f(-0.05f, 0.34f, 0.74f);
                glEnd();

                glBegin(GL_TRIANGLES);
                    glNormal3f(0.0f, 1.0f, 0.0f);
                    glVertex3f(-0.05f, 0.34f, 0.74f);
                    glVertex3f( 0.05f, 0.34f, 0.74f);
                    glVertex3f( 0.00f, 0.34f, 0.805f);
                glEnd();

                glColor3f(corR * 0.9f, corG * 0.9f, corB * 0.9f);
                glBegin(GL_QUADS);
                    glNormal3f(0.0f, 1.0f, 0.0f);
                    glVertex3f(-0.08f, 0.35f, 0.51f);
                    glVertex3f( 0.08f, 0.35f, 0.51f);
                    glVertex3f( 0.08f, 0.35f, 0.545f);
                    glVertex3f(-0.08f, 0.35f, 0.545f);
                glEnd();
            glPopMatrix();
        }
        glColor3f(corR, corG, corB);

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 1.12f);
            gluCylinder(quad, 0.32, 0.42, 0.10, 24, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 1.22f);
            gluCylinder(quad, 0.42, 0.42, 0.25, 24, 1);
            glTranslatef(0.0f, 0.0f, 0.25f);
            gluDisk(quad, 0.0, 0.42, 24, 1);
        glPopMatrix();

        desenhaFiadasTijolos(0.42f, 0.42f, 1.22f, 1.47f, 2, 16, vincoR, vincoG, vincoB);

        for (int i = 0; i < 4; i++) {
            glPushMatrix();
                glTranslatef(0.0f, 0.0f, 1.47f);
                glRotatef(i * 90.0f, 0.0f, 0.0f, 1.0f);

                glBegin(GL_QUADS);
                    glNormal3f(0.0f, -1.0f, 0.0f);
                    glVertex3f(-0.10f, 0.30f, 0.0f);
                    glVertex3f( 0.10f, 0.30f, 0.0f);
                    glVertex3f( 0.10f, 0.30f, 0.12f);
                    glVertex3f(-0.10f, 0.30f, 0.12f);

                    glNormal3f(0.0f, 1.0f, 0.0f);
                    glVertex3f(-0.10f, 0.42f, 0.0f);
                    glVertex3f(-0.10f, 0.42f, 0.12f);
                    glVertex3f( 0.10f, 0.42f, 0.12f);
                    glVertex3f( 0.10f, 0.42f, 0.0f);

                    glNormal3f(0.0f, 0.0f, 1.0f);
                    glVertex3f(-0.10f, 0.30f, 0.12f);
                    glVertex3f( 0.10f, 0.30f, 0.12f);
                    glVertex3f( 0.10f, 0.42f, 0.12f);
                    glVertex3f(-0.10f, 0.42f, 0.12f);

                    glNormal3f(-1.0f, 0.0f, 0.0f);
                    glVertex3f(-0.10f, 0.30f, 0.0f);
                    glVertex3f(-0.10f, 0.42f, 0.0f);
                    glVertex3f(-0.10f, 0.42f, 0.12f);
                    glVertex3f(-0.10f, 0.30f, 0.12f);

                    glNormal3f(1.0f, 0.0f, 0.0f);
                    glVertex3f(0.10f, 0.30f, 0.0f);
                    glVertex3f(0.10f, 0.30f, 0.12f);
                    glVertex3f(0.10f, 0.42f, 0.12f);
                    glVertex3f(0.10f, 0.42f, 0.0f);
                glEnd();
            glPopMatrix();
        }

        desenhaAnelAramado(0.38f, 0.22f, vincoR, vincoG, vincoB);
        desenhaAnelAramado(0.32f, 1.12f, vincoR, vincoG, vincoB);

        gluDeleteQuadric(quad);
        glEnable(GL_LIGHTING);
    glPopMatrix();

    if (colisorOut != nullptr) {
        colisorOut->centroX = posXReal;
        colisorOut->centroY = posYReal;
        colisorOut->minZ    = 0.0f;
        colisorOut->maxZ    = (1.47f + 0.12f) * ESCALA_PECAS_XADREZ;
        colisorOut->raio    = 0.50f * ESCALA_PECAS_XADREZ;
    }
}

#endif // XADREZ_TORRE_H