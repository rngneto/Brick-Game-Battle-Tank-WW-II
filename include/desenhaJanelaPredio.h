#ifndef DESENHA_JANELA_PREDIO_H
#define DESENHA_JANELA_PREDIO_H

#include <cmath>
#include "dependencias.h"
#include "prediosComuns.h"
#include "todasTexturas.h"

// ========================================================================
// JANELA (Moldura de madeira + peitoril de pedra + vidro + travessas em cruz)
//
// Janela genérica: funciona tanto na fachada (varia em X) quanto nas
// laterais (varia em Y), bastando informar os dois pontos extremos da
// base (x0,y0)-(x1,y1) e a normal (nx,ny) que aponta para fora da parede.
// ========================================================================
inline void desenhaJanelaPredio(float x0, float y0, float x1, float y1,
                                 float zBase, float alturaJ, float nx, float ny) {
    float dx = x1 - x0, dy = y1 - y0;
    float comp = sqrtf(dx * dx + dy * dy);
    float ex = (comp > 0.0001f) ? dx / comp : 0.0f;
    float ey = (comp > 0.0001f) ? dy / comp : 0.0f;
    float m = 0.025f; // espessura da moldura

    float fx0 = x0 - ex * m, fy0 = y0 - ey * m;
    float fx1 = x1 + ex * m, fy1 = y1 + ey * m;

    // 1. PEITORIL (soleira de pedra/cimento, volume 3D com textura de cimento)
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[4]); // Cimento
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor3f(0.8431f, 0.7412f, 0.6118f); // Tom bege (215, 189, 156)

    float offPeitoril = 0.06f, altPeitoril = 0.04f, folgaPeitoril = 0.05f;

    float sx0 = fx0 - ex * folgaPeitoril, sy0 = fy0 - ey * folgaPeitoril;
    float sx1 = fx1 + ex * folgaPeitoril, sy1 = fy1 + ey * folgaPeitoril;
    float zTopoPeitoril = zBase, zBasePeitoril = zBase - altPeitoril;

    glBegin(GL_QUADS);
        // Face frontal (saliente, voltada para fora)
        glTexCoord2f(0.0f, 0.0f); glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zBasePeitoril);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zBasePeitoril);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zTopoPeitoril);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zTopoPeitoril);

        // Topo (a "prateleira" do peitoril, da parede até a ponta saliente)
        glTexCoord2f(0.0f, 0.0f); glVertex3f(sx0, sy0, zTopoPeitoril);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(sx1, sy1, zTopoPeitoril);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zTopoPeitoril);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zTopoPeitoril);

        // Base (parte de baixo, da parede até a ponta saliente)
        glTexCoord2f(0.0f, 0.0f); glVertex3f(sx1, sy1, zBasePeitoril);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(sx0, sy0, zBasePeitoril);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zBasePeitoril);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zBasePeitoril);

        // Ponta esquerda
        glTexCoord2f(0.0f, 0.0f); glVertex3f(sx0, sy0, zBasePeitoril);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zBasePeitoril);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zTopoPeitoril);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(sx0, sy0, zTopoPeitoril);

        // Ponta direita
        glTexCoord2f(0.0f, 0.0f); glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zBasePeitoril);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(sx1, sy1, zBasePeitoril);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(sx1, sy1, zTopoPeitoril);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zTopoPeitoril);
    glEnd();
    glPopAttrib();

    // 2. MOLDURA EXTERNA (madeira escura, como na referência)
    glColor3f(0.20f, 0.12f, 0.07f);
    float offFrame = 0.020f;
    glBegin(GL_QUADS);
        glVertex3f(fx0 + nx * offFrame, fy0 + ny * offFrame, zBase);
        glVertex3f(fx1 + nx * offFrame, fy1 + ny * offFrame, zBase);
        glVertex3f(fx1 + nx * offFrame, fy1 + ny * offFrame, zBase + alturaJ + m * 2.0f);
        glVertex3f(fx0 + nx * offFrame, fy0 + ny * offFrame, zBase + alturaJ + m * 2.0f);
    glEnd();

    // 3. VIDRO (recuado dentro da moldura)
    // Adicionamos o GL_LIGHTING_BIT no PushAttrib para manipular a emissão de luz
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[29]); // 29 = vidro1
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    // Semente única baseada na posição local da janela no prédio
    int seed = (int)(std::abs(x0 * 12.3f + y0 * 7.1f + zBase * 19.4f));

    if (faseAtual == 2 && seed % 5 == 0) {
        // 20% DAS JANELAS: ACESAS (Luz interna quente)
        glColor3f(0.9f, 0.8f, 0.5f);

        GLfloat emissaoLuz[] = { 0.4f, 0.35f, 0.1f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emissaoLuz);
    } else {
        // 80% DAS JANELAS: APAGADAS (Refletindo a penumbra)
        if (faseAtual == 2) {
            glColor3f(0.12f, 0.12f, 0.15f); // Azul escuro
        } else {
            glColor3f(1.0f, 1.0f, 1.0f); // Fase 1 continua branca normal
        }

        GLfloat semEmissao[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, semEmissao);
    }

    float offGlass = 0.022f;
    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x0 + nx * offGlass, y0 + ny * offGlass, zBase + m);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x1 + nx * offGlass, y1 + ny * offGlass, zBase + m);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x1 + nx * offGlass, y1 + ny * offGlass, zBase + alturaJ + m);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x0 + nx * offGlass, y0 + ny * offGlass, zBase + alturaJ + m);
    glEnd();

    // Restaura os estados anteriores do OpenGL
    glPopAttrib();

    // 4. TRAVESSAS (cruzeta central dividindo o vidro em 4, como na referência)
    glColor3f(0.20f, 0.12f, 0.07f);
    float espT = 0.011f;
    float offTrav = 0.024f;
    float midX = (x0 + x1) * 0.5f, midY = (y0 + y1) * 0.5f;
    float midZ = zBase + m + alturaJ * 0.5f;
    glBegin(GL_QUADS);
        // travessa vertical
        glVertex3f(midX - ex * espT + nx * offTrav, midY - ey * espT + ny * offTrav, zBase + m);
        glVertex3f(midX + ex * espT + nx * offTrav, midY + ey * espT + ny * offTrav, zBase + m);
        glVertex3f(midX + ex * espT + nx * offTrav, midY + ey * espT + ny * offTrav, zBase + alturaJ + m);
        glVertex3f(midX - ex * espT + nx * offTrav, midY - ey * espT + ny * offTrav, zBase + alturaJ + m);

        // travessa horizontal
        glVertex3f(x0 + nx * offTrav, y0 + ny * offTrav, midZ - espT);
        glVertex3f(x1 + nx * offTrav, y1 + ny * offTrav, midZ - espT);
        glVertex3f(x1 + nx * offTrav, y1 + ny * offTrav, midZ + espT);
        glVertex3f(x0 + nx * offTrav, y0 + ny * offTrav, midZ + espT);
    glEnd();
}

#endif // DESENHA_JANELA_PREDIO_H
