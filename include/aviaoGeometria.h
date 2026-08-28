#ifndef AVIAO_GEOMETRIA_H
#define AVIAO_GEOMETRIA_H

#include <cmath>
#include "dependencias.h"
#include "desenhaCubo.h"
#include "insigniaAlemanha.h"
#include "insigniaBrasil.h"

inline void desenhaGeometriaAviaoAlemao(bool caindo = false, bool impactoChao = false) {
    float t = 1.0f;
    glPushMatrix();
    glDisable(GL_LIGHTING);

    float fDano = 1.0f;
    if (caindo && !impactoChao) {
        timerPiscaDano += 0.2f;
        fDano = (std::sin(timerPiscaDano) > 0.0f) ? 0.25f : 0.85f;
    } else if (impactoChao) {
        fDano = 0.35f;
    }

    desenhaCubo(0.0f,  2.0f, 0.0f, t, 0.15f * fDano, 0.15f * fDano, 0.15f * fDano);
    desenhaCubo(0.0f,  1.0f, 0.0f, t, 0.15f * fDano, 0.15f * fDano, 0.15f * fDano);
    desenhaCubo(0.0f,  0.0f, 0.0f, t, 0.15f * fDano, 0.15f * fDano, 0.15f * fDano);
    desenhaCubo(0.0f, -1.0f, 0.0f, t, 0.10f * fDano, 0.10f * fDano, 0.10f * fDano);
    desenhaCubo(0.0f, -2.0f, 0.0f, t, 0.10f * fDano, 0.10f * fDano, 0.10f * fDano);

    desenhaCubo(-1.0f, 0.0f, 0.0f, t, 0.85f * fDano, 0.0f, 0.0f);
    desenhaCubo(-2.0f, 0.0f, 0.0f, t, 0.85f * fDano, 0.0f, 0.0f);

    glPushMatrix();
        if (impactoChao) {
            glTranslatef(-0.15f, 0.05f, 0.0f);
            glRotatef(8.0f, 0.0f, 0.0f, 1.0f);
        }
        desenhaCubo(-3.0f, 0.0f, 0.0f, t, 0.85f * fDano, 0.0f, 0.0f);
    glPopMatrix();

    desenhaCubo( 1.0f, 0.0f, 0.0f, t, 0.85f * fDano, 0.0f, 0.0f);
    desenhaCubo( 2.0f, 0.0f, 0.0f, t, 0.85f * fDano, 0.0f, 0.0f);

    glPushMatrix();
        if (impactoChao) {
            glTranslatef(0.15f, -0.05f, 0.0f);
            glRotatef(-10.0f, 0.0f, 0.0f, 1.0f);
        }
        desenhaCubo( 3.0f, 0.0f, 0.0f, t, 0.85f * fDano, 0.0f, 0.0f);
    glPopMatrix();

    desenhaCubo(0.0f, -2.0f, 1.0f, t, 0.8f * fDano, 0.6f * fDano, 0.0f);
    desenhaCubo(-1.0f, -2.0f, 0.0f, t, 0.8f * fDano, 0.6f * fDano, 0.0f);
    desenhaCubo( 1.0f, -2.0f, 0.0f, t, 0.8f * fDano, 0.6f * fDano, 0.0f);

    glPushMatrix();
        glTranslatef(0.0f, 0.5f, 0.51f);
        glColor3f(1.0f * fDano, 1.0f * fDano, 1.0f * fDano);
        desenhaInsigniaAlemanha(1.2f); 
    glPopMatrix();

    glEnable(GL_LIGHTING);
    glPopMatrix();
}

inline void desenhaGeometriaAviaoBrasil() {
    float t = 1.0f;
    glPushMatrix();
    glDisable(GL_LIGHTING);

    desenhaCubo(0.0f,  2.0f, 0.0f, t, 0.0f, 0.45f, 0.15f);
    desenhaCubo(0.0f,  1.0f, 0.0f, t, 0.0f, 0.45f, 0.15f);
    desenhaCubo(0.0f,  0.0f, 0.0f, t, 0.0f, 0.45f, 0.15f);
    desenhaCubo(0.0f, -1.0f, 0.0f, t, 0.0f, 0.45f, 0.15f);
    desenhaCubo(0.0f, -2.0f, 0.0f, t, 0.0f, 0.45f, 0.15f);

    desenhaCubo(-1.0f, 0.0f, 0.0f, t, 1.0f, 0.82f, 0.0f);
    desenhaCubo(-2.0f, 0.0f, 0.0f, t, 1.0f, 0.82f, 0.0f);
    desenhaCubo(-3.0f, 0.0f, 0.0f, t, 1.0f, 0.82f, 0.0f);

    desenhaCubo( 1.0f, 0.0f, 0.0f, t, 1.0f, 0.82f, 0.0f);
    desenhaCubo( 2.0f, 0.0f, 0.0f, t, 1.0f, 0.82f, 0.0f);
    desenhaCubo( 3.0f, 0.0f, 0.0f, t, 1.0f, 0.82f, 0.0f);

    desenhaCubo(0.0f, -2.0f, 1.0f, t, 0.0f, 0.2f, 0.65f);
    desenhaCubo(-1.0f, -2.0f, 0.0f, t, 1.0f, 0.82f, 0.0f);
    desenhaCubo( 1.0f, -2.0f, 0.0f, t, 1.0f, 0.82f, 0.0f);

    glPushMatrix();
        glTranslatef(0.0f, 0.5f, 0.52f); 
        desenhaInsigniaBrasil2D(0.48f);   
    glPopMatrix();

    glEnable(GL_LIGHTING);
    glPopMatrix();
}

#endif // AVIAO_GEOMETRIA_H