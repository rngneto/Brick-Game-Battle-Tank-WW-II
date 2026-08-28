#ifndef DESENHA_PRIMITIVAS_PREDIOS_H
#define DESENHA_PRIMITIVAS_PREDIOS_H

#include <cmath>
#include "dependencias.h"

// Desenha um cilindro fechado orientado no eixo Z.
inline void desenhaCilindroPredio(float raio, float comprimento, int fatias = 16) {
    GLUquadric* quad = gluNewQuadric();
    if (!quad) return;

    gluQuadricNormals(quad, GLU_SMOOTH);
    gluCylinder(quad, raio, raio, comprimento, fatias, 1);

    // Tampa inferior
    glPushMatrix();
        glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
        gluDisk(quad, 0.0f, raio, fatias, 1);
    glPopMatrix();

    // Tampa superior
    glPushMatrix();
        glTranslatef(0.0f, 0.0f, comprimento);
        gluDisk(quad, 0.0f, raio, fatias, 1);
    glPopMatrix();

    gluDeleteQuadric(quad);
}

// Prisma retangular usado nos degraus.
inline void desenhaPrismaPredio(float x0, float x1,
                                float y0, float y1,
                                float z0, float z1) {
    glBegin(GL_QUADS);
        // Topo
        glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1);
        glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);

        // Base
        glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
        glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0);

        // Frente
        glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
        glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);

        // Fundo
        glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0);
        glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1);

        // Lateral esquerda
        glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0);
        glVertex3f(x0, y1, z1); glVertex3f(x0, y0, z1);

        // Lateral direita
        glVertex3f(x1, y1, z0); glVertex3f(x1, y0, z0);
        glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1);
    glEnd();
}

#endif // DESENHA_PRIMITIVAS_PREDIOS_H
