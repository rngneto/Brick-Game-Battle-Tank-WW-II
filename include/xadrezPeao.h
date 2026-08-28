#ifndef XADREZ_PEAO_H
#define XADREZ_PEAO_H

#include "cilindroEnvolvente.h"
#include "dependencias.h"
#include "xadrezAuxiliares.h"
#include "xadrezConstantes.h"

inline void desenhaPeaoXadrez(float x, float y, float rot, bool eBranco = true, CilindroEnvolvente* colisorOut = nullptr) {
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
            vincoR = 0.60f; vincoG = 0.57f; vincoB = 0.50f;
        } else {
            corR = 0.18f; corG = 0.18f; corB = 0.22f;
            vincoR = 0.40f; vincoG = 0.40f; vincoB = 0.48f;
        }
        glColor3f(corR, corG, corB);

        gluDisk(quad, 0.0, 0.44, 24, 1);
        gluCylinder(quad, 0.44, 0.36, 0.10, 24, 1);

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.10f);
            gluCylinder(quad, 0.36, 0.28, 0.08, 24, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.18f);
            gluCylinder(quad, 0.28, 0.13, 0.35, 24, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.53f);
            gluCylinder(quad, 0.13, 0.15, 0.32, 24, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.85f);
            gluCylinder(quad, 0.15, 0.20, 0.05, 24, 1);
            glTranslatef(0.0f, 0.0f, 0.05f);
            gluCylinder(quad, 0.20, 0.15, 0.05, 24, 1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 1.08f);
            gluSphere(quad, 0.22, 20, 20);
        glPopMatrix();

        desenhaAnelAramado(0.28f, 0.18f, vincoR, vincoG, vincoB);
        desenhaAnelAramado(0.13f, 0.53f, vincoR, vincoG, vincoB);
        desenhaAnelAramado(0.20f, 0.90f, vincoR, vincoG, vincoB);

        gluDeleteQuadric(quad);
        glEnable(GL_LIGHTING);
    glPopMatrix();

    if (colisorOut != nullptr) {
        colisorOut->centroX = posXReal;
        colisorOut->centroY = posYReal;
        colisorOut->minZ    = 0.0f;
        colisorOut->maxZ    = (1.08f + 0.22f) * ESCALA_PECAS_XADREZ;
        colisorOut->raio    = 0.44f * ESCALA_PECAS_XADREZ;
    }
}

#endif // XADREZ_PEAO_H