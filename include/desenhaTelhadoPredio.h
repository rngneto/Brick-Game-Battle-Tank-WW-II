#ifndef DESENHA_TELHADO_PREDIO_H
#define DESENHA_TELHADO_PREDIO_H

#include "dependencias.h"
#include "todasTexturas.h"

// ========================================================================
// TELHADO DE DUAS ÁGUAS: CUMEEIRA PARALELA À PROFUNDIDADE (EIXO Y)
// As águas descem para as laterais esquerda e direita.
// ========================================================================
inline void desenhaTelhadoPredio(float x, float y, float l, float p, float h,
                                  float beiral, float hTelhado) {
    float meioX = x + l * 0.5f;

    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[17]); // Telhado
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    // Telhado ainda mais escuro que antes: silhueta quase preta contra o céu
    glColor3f(0.22f, 0.20f, 0.20f);

    glBegin(GL_QUADS);
        // Água esquerda
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x - beiral, y + beiral, h);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(meioX, y + beiral, h + hTelhado);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(meioX, y - p - beiral, h + hTelhado);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x - beiral, y - p - beiral, h);

        // Água direita
        glTexCoord2f(0.0f, 0.0f); glVertex3f(meioX, y + beiral, h + hTelhado);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x + l + beiral, y + beiral, h);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x + l + beiral, y - p - beiral, h);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(meioX, y - p - beiral, h + hTelhado);
    glEnd();
    glDisable(GL_TEXTURE_2D);

    // EMPENAS NA FRENTE E ATRÁS
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[4]); // Cimento
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor3f(0.10f, 0.10f, 0.10f);

    glBegin(GL_TRIANGLES);
        // Empena frontal
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, h);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x + l, y, h);
        glTexCoord2f(0.5f, 1.0f); glVertex3f(meioX, y, h + hTelhado);

        // Empena traseira
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x + l, y - p, h);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x, y - p, h);
        glTexCoord2f(0.5f, 1.0f); glVertex3f(meioX, y - p, h + hTelhado);
    glEnd();
    glDisable(GL_TEXTURE_2D);

    glPopAttrib();
}

#endif // DESENHA_TELHADO_PREDIO_H
