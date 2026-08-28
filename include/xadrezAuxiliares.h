#ifndef XADREZ_AUXILIARES_H
#define XADREZ_AUXILIARES_H

#include <cmath>
#include "dependencias.h"

inline void desenhaAnelAramado(float r, float z, float rL, float gL, float bL) {
    glPushMatrix();
        glTranslatef(0.0f, 0.0f, z);
        glColor3f(rL, gL, bL);
        glLineWidth(1.8f);
        glBegin(GL_LINE_LOOP);
            for (int k = 0; k < 32; k++) {
                float ang = 2.0f * 3.14159265f * k / 32.0f;
                glVertex3f(r * cosf(ang), r * sinf(ang), 0.0f);
            }
        glEnd();
    glPopMatrix();
}

inline void desenhaFiadasTijolos(float rBase, float rTopo, float zBase, float zTopo,
                                 int numFiadas, int tijolosPorFiada,
                                 float corR, float corG, float corB) {
    glColor3f(corR, corG, corB);
    glLineWidth(1.2f);
    float alturaFiada = (zTopo - zBase) / (float)numFiadas;

    for (int f = 0; f <= numFiadas; f++) {
        float t = (float)f / (float)numFiadas;
        float z = zBase + f * alturaFiada;
        float r = rBase + (rTopo - rBase) * t;
        glPushMatrix();
            glTranslatef(0.0f, 0.0f, z);
            glBegin(GL_LINE_LOOP);
                for (int k = 0; k < 40; k++) {
                    float ang = 2.0f * 3.14159265f * k / 40.0f;
                    glVertex3f(r * cosf(ang), r * sinf(ang), 0.0f);
                }
            glEnd();
        glPopMatrix();
    }

    for (int f = 0; f < numFiadas; f++) {
        float tMeio = ((float)f + 0.5f) / (float)numFiadas;
        float rMeio = rBase + (rTopo - rBase) * tMeio;
        float zIni = zBase + f * alturaFiada;
        float zFim = zIni + alturaFiada;
        float offset = (f % 2 == 0) ? 0.0f : (3.14159265f / tijolosPorFiada);

        glBegin(GL_LINES);
            for (int j = 0; j < tijolosPorFiada; j++) {
                float ang = offset + 2.0f * 3.14159265f * j / tijolosPorFiada;
                float x1 = rMeio * cosf(ang), y1 = rMeio * sinf(ang);
                glVertex3f(x1, y1, zIni);
                glVertex3f(x1, y1, zFim);
            }
        glEnd();
    }
}

inline void desenhaFiletesVerticais(float rBase, float rTopo, float zBase, float zTopo,
                                   int quantidade, float corR, float corG, float corB) {
    glColor3f(corR, corG, corB);
    glLineWidth(1.0f);
    const int segs = 8;
    for (int i = 0; i < quantidade; i++) {
        float ang = 2.0f * 3.14159265f * i / quantidade;
        float cosA = cosf(ang), sinA = sinf(ang);
        glBegin(GL_LINE_STRIP);
            for (int s = 0; s <= segs; s++) {
                float t = (float)s / segs;
                float z = zBase + (zTopo - zBase) * t;
                float r = rBase + (rTopo - rBase) * t;
                glVertex3f(r * cosA, r * sinA, z);
            }
        glEnd();
    }
}

inline void desenhaColarDeJoias(float raio, float z, int quantidade, float tamanho,
                               float rJ, float gJ, float bJ) {
    glColor3f(rJ, gJ, bJ);
    for (int i = 0; i < quantidade; i++) {
        float ang = 2.0f * 3.14159265f * i / quantidade;
        glPushMatrix();
            glTranslatef(raio * cosf(ang), raio * sinf(ang), z);
            glutSolidSphere(tamanho, 8, 8);
        glPopMatrix();
    }
}

#endif // XADREZ_AUXILIARES_H