#ifndef XADREZ_DAMA_H
#define XADREZ_DAMA_H

#include "cilindroEnvolvente.h"
#include "dependencias.h"
#include "xadrezAuxiliares.h"
#include "xadrezConstantes.h"

inline void desenhaDamaXadrez(float x, float y, float rot, bool eBranco = true, CilindroEnvolvente* colisorOut = nullptr) {
    float posXReal = x * ESCALA_PECAS_XADREZ;
    float posYReal = y * ESCALA_PECAS_XADREZ;

    glPushMatrix();
        glTranslatef(x, y, 0.0f);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);
 
        glDisable(GL_TEXTURE_2D);
        GLUquadric* quad = gluNewQuadric();
        gluQuadricNormals(quad, GLU_SMOOTH);
 
        float corR, corG, corB, vincoR, vincoG, vincoB;
        float joiaR = 0.72f, joiaG = 0.07f, joiaB = 0.12f;
 
        if (eBranco) {
            corR = 0.88f; corG = 0.85f; corB = 0.78f;
            vincoR = 0.60f; vincoG = 0.57f; vincoB = 0.50f;
        } else {
            corR = 0.18f; corG = 0.18f; corB = 0.22f;
            vincoR = 0.40f; vincoG = 0.40f; vincoB = 0.48f;
        }
        glColor3f(corR, corG, corB);
 
        gluDisk(quad, 0.0, 0.52, 24, 1);
        gluCylinder(quad, 0.52, 0.44, 0.10, 24, 1);
 
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.10f);
            gluCylinder(quad, 0.44, 0.38, 0.10, 24, 1);
        glPopMatrix();
 
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.20f);
            gluCylinder(quad, 0.38, 0.18, 0.50, 24, 1);
        glPopMatrix();
 
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 0.70f);
            gluCylinder(quad, 0.18, 0.22, 0.45, 24, 1);
        glPopMatrix();
 
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 1.15f);
            gluCylinder(quad, 0.22, 0.28, 0.08, 24, 1);
        glPopMatrix();
 
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 1.23f);
            gluCylinder(quad, 0.28, 0.42, 0.22, 24, 1);
            glTranslatef(0.0f, 0.0f, 0.22f);
            gluDisk(quad, 0.0, 0.42, 24, 1);
        glPopMatrix();
 
        for (int i = 0; i < 6; i++) {
            glPushMatrix();
                glTranslatef(0.0f, 0.0f, 1.45f);
                glRotatef(i * 60.0f, 0.0f, 0.0f, 1.0f);
 
                glColor3f(corR, corG, corB);
                glBegin(GL_TRIANGLES);
                    glNormal3f(0.0f, 0.8f, 0.4f);
                    glVertex3f(-0.07f, 0.39f, 0.0f);
                    glVertex3f( 0.07f, 0.39f, 0.0f);
                    glVertex3f( 0.00f, 0.41f, 0.10f);
                glEnd();
            glPopMatrix();
        }
 
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 1.50f);
            glColor3f(corR, corG, corB);
            gluSphere(quad, 0.18, 16, 16);
        glPopMatrix();
 
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, 1.45f + 0.18f);
            glColor3f(joiaR, joiaG, joiaB);
            glPushMatrix();
                glTranslatef(0.0f, 0.0f, 0.09f);
                glScalef(0.045f, 0.045f, 0.18f);
                glutSolidCube(1.0);
            glPopMatrix();
            glPushMatrix();
                glTranslatef(0.0f, 0.0f, 0.13f);
                glScalef(0.17f, 0.045f, 0.045f);
                glutSolidCube(1.0);
            glPopMatrix();
        glPopMatrix();
 
        desenhaColarDeJoias(0.255f, 1.16f, 8, 0.040f, joiaR, joiaG, joiaB);
        desenhaColarDeJoias(0.19f, 0.71f, 6, 0.032f, joiaR, joiaG, joiaB);
        desenhaFiletesVerticais(0.36f, 0.18f, 0.22f, 0.70f, 18, vincoR, vincoG, vincoB);
        desenhaAnelAramado(0.44f, 0.10f, vincoR, vincoG, vincoB);
        desenhaAnelAramado(0.18f, 0.70f, vincoR, vincoG, vincoB);
        desenhaAnelAramado(0.28f, 1.23f, vincoR, vincoG, vincoB);
 
        gluDeleteQuadric(quad);
        glEnable(GL_LIGHTING);
    glPopMatrix();

    if (colisorOut != nullptr) {
        colisorOut->centroX = posXReal;
        colisorOut->centroY = posYReal;
        colisorOut->minZ    = 0.0f;
        colisorOut->maxZ    = (1.45f + 0.18f + 0.18f) * ESCALA_PECAS_XADREZ;
        colisorOut->raio    = 0.52f * ESCALA_PECAS_XADREZ;
    }
}

#endif // XADREZ_DAMA_H