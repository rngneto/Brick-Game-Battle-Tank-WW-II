#ifndef DESENHA_CASARAO_PAREDES_H
#define DESENHA_CASARAO_PAREDES_H

#include <cmath>
#include "dependencias.h"
#include "prediosComuns.h"
#include "tanqueJogador.h"

// ============================================================================
// MÓDULOS SEPARADOS DO CASARÃO
// ============================================================================

inline void desenhaParedesCasarao(float x, float y, float l, float p, float h, float wWing, float pWing, float hWing, float bR, float bG, float bB) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[6]);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    // Garante que o degradê (corBase -> corTopo) seja interpolado por vértice.
    // Sem isso, se algo antes deixou o estado em GL_FLAT, a parede toda sai
    // com a cor de um único vértice (sem gradiente).
    glShadeModel(GL_SMOOTH);

    // Degradê vertical: base ainda visível (pega o clarão do poste/farol),
    // topo mergulhado na escuridão — a mesma lógica aplicada nos prédios.
    float corBase[3] = { bR, bG, bB };
    float corTopo[3] = { bR * 0.15f, bG * 0.15f, bB * 0.17f };

    auto desenhaBlocoParedes = [&](float ax, float ay, float al, float ap, float ah) {
        float rX = al / 4.0f;
        float rY = ap / 4.0f;
        float rZ = ah / 4.0f;

        glBegin(GL_QUADS);
            // Frente
            glNormal3f(0.0f, 1.0f, 0.0f);
            glColor3fv(corBase); glTexCoord2f(0, 0);   glVertex3f(ax, ay, 0.0f);
            glColor3fv(corBase); glTexCoord2f(rX, 0);  glVertex3f(ax + al, ay, 0.0f);
            glColor3fv(corTopo); glTexCoord2f(rX, rZ); glVertex3f(ax + al, ay, ah);
            glColor3fv(corTopo); glTexCoord2f(0, rZ);  glVertex3f(ax, ay, ah);
            // Trás
            glNormal3f(0.0f, -1.0f, 0.0f);
            glColor3fv(corBase); glTexCoord2f(0, 0);   glVertex3f(ax, ay - ap, 0.0f);
            glColor3fv(corBase); glTexCoord2f(rX, 0);  glVertex3f(ax + al, ay - ap, 0.0f);
            glColor3fv(corTopo); glTexCoord2f(rX, rZ); glVertex3f(ax + al, ay - ap, ah);
            glColor3fv(corTopo); glTexCoord2f(0, rZ);  glVertex3f(ax, ay - ap, ah);
            // Esquerda
            glNormal3f(-1.0f, 0.0f, 0.0f);
            glColor3fv(corBase); glTexCoord2f(0, 0);   glVertex3f(ax, ay, 0.0f);
            glColor3fv(corBase); glTexCoord2f(rY, 0);  glVertex3f(ax, ay - ap, 0.0f);
            glColor3fv(corTopo); glTexCoord2f(rY, rZ); glVertex3f(ax, ay - ap, ah);
            glColor3fv(corTopo); glTexCoord2f(0, rZ);  glVertex3f(ax, ay, ah);
            // Direita
            glNormal3f(1.0f, 0.0f, 0.0f);
            glColor3fv(corBase); glTexCoord2f(0, 0);   glVertex3f(ax + al, ay, 0.0f);
            glColor3fv(corBase); glTexCoord2f(rY, 0);  glVertex3f(ax + al, ay - ap, 0.0f);
            glColor3fv(corTopo); glTexCoord2f(rY, rZ); glVertex3f(ax + al, ay - ap, ah);
            glColor3fv(corTopo); glTexCoord2f(0, rZ);  glVertex3f(ax + al, ay, ah);
        glEnd();
    };

    desenhaBlocoParedes(x, y, l, p, h);
    desenhaBlocoParedes(x, y - p + 0.1f, wWing, pWing, hWing);
    desenhaBlocoParedes(x + l - wWing, y - p + 0.1f, wWing, pWing, hWing);
}

#endif // DESENHA_CASARAO_PAREDES_H