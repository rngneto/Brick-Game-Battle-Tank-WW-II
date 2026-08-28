#ifndef DESENHA_CORPO_PREDIO_H
#define DESENHA_CORPO_PREDIO_H

#include "dependencias.h"
#include "todasTexturas.h"
#include "flagsPredios.h"

// ========================================================================
// CORPO PRINCIPAL: TEXTURA DE TIJOLOS + NÉVOA DE ALTURA OVERLAY
// ========================================================================
inline void desenhaCorpoPredio(float x, float y, float l, float p, float h,
                                const float corBase[3]) {
    // Salva os estados para não bagunçar o resto do cenário
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // --------------------------------------------------------------------
    // PASSO 1: DESENHA A PAREDE REAL (Reage à Luz e tem Textura)
    // --------------------------------------------------------------------
    glColor3fv(corBase);

    if (exibeTexturaFase2) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, id_texturas[22]); // Tijolos
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

        glBegin(GL_QUADS);
            // Frente
            glNormal3f(0.0f, 1.0f, 0.0f); 
            glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, 0.0f);
            glTexCoord2f(l / 4.0f, 0.0f); glVertex3f(x + l, y, 0.0f);
            glTexCoord2f(l / 4.0f, h / 4.0f); glVertex3f(x + l, y, h);
            glTexCoord2f(0.0f, h / 4.0f); glVertex3f(x, y, h);

            // Tras
            glNormal3f(0.0f, -1.0f, 0.0f); 
            glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y - p, 0.0f);
            glTexCoord2f(l / 4.0f, 0.0f); glVertex3f(x + l, y - p, 0.0f);
            glTexCoord2f(l / 4.0f, h / 4.0f); glVertex3f(x + l, y - p, h);
            glTexCoord2f(0.0f, h / 4.0f); glVertex3f(x, y - p, h);

            // Esquerda
            glNormal3f(-1.0f, 0.0f, 0.0f); 
            glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, 0.0f);
            glTexCoord2f(p / 4.0f, 0.0f); glVertex3f(x, y - p, 0.0f);
            glTexCoord2f(p / 4.0f, h / 4.0f); glVertex3f(x, y - p, h);
            glTexCoord2f(0.0f, h / 4.0f); glVertex3f(x, y, h);

            // Direita
            glNormal3f(1.0f, 0.0f, 0.0f); 
            glTexCoord2f(0.0f, 0.0f); glVertex3f(x + l, y, 0.0f);
            glTexCoord2f(p / 4.0f, 0.0f); glVertex3f(x + l, y - p, 0.0f);
            glTexCoord2f(p / 4.0f, h / 4.0f); glVertex3f(x + l, y - p, h);
            glTexCoord2f(0.0f, h / 4.0f); glVertex3f(x + l, y, h);
        glEnd();
        glDisable(GL_TEXTURE_2D);
    } else {
        glBegin(GL_QUADS);
            // Frente
            glNormal3f(0.0f, 1.0f, 0.0f);
            glVertex3f(x, y, 0.0f); glVertex3f(x + l, y, 0.0f);
            glVertex3f(x + l, y, h); glVertex3f(x, y, h);

            // Tras
            glNormal3f(0.0f, -1.0f, 0.0f);
            glVertex3f(x, y - p, 0.0f); glVertex3f(x + l, y - p, 0.0f);
            glVertex3f(x + l, y - p, h); glVertex3f(x, y - p, h);

            // Esquerda
            glNormal3f(-1.0f, 0.0f, 0.0f);
            glVertex3f(x, y, 0.0f); glVertex3f(x, y - p, 0.0f);
            glVertex3f(x, y - p, h); glVertex3f(x, y, h);

            // Direita
            glNormal3f(1.0f, 0.0f, 0.0f);
            glVertex3f(x + l, y, 0.0f); glVertex3f(x + l, y - p, 0.0f);
            glVertex3f(x + l, y - p, h); glVertex3f(x + l, y, h);
        glEnd();
    }

    // --------------------------------------------------------------------
    // PASSO 2: A NÉVOA DE ALTURA (A "Mágica" do Efeito Noturno)
    // --------------------------------------------------------------------
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING); // Essa névoa ignora a luz, é uma sombra falsa
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glShadeModel(GL_SMOOTH); // ESSENCIAL: garante que o gradiente seja interpolado por vértice
                              // (sem isso, se algo antes deixou o estado em GL_FLAT, o quad
                              // inteiro fica com a cor de um único vértice, sem gradiente)

    // GL_LEQUAL permite desenhar a névoa na exata mesma coordenada da parede sem dar "piscada" (Z-fighting)
    glDepthFunc(GL_LEQUAL); 

    float alphaBase = 0.0f;  // Base do prédio é 100% transparente (mostra a luz)
    float alphaTopo = 0.88f; // Topo do prédio recebe 88% de escuridão opaca!

    glBegin(GL_QUADS);
        // Frente
        glColor4f(0.05f, 0.02f, 0.02f, alphaBase); glVertex3f(x, y, 0.0f);
        glColor4f(0.05f, 0.02f, 0.02f, alphaBase); glVertex3f(x + l, y, 0.0f);
        glColor4f(0.05f, 0.02f, 0.02f, alphaTopo); glVertex3f(x + l, y, h);
        glColor4f(0.05f, 0.02f, 0.02f, alphaTopo); glVertex3f(x, y, h);
        // Tras
        glColor4f(0.05f, 0.02f, 0.02f, alphaBase); glVertex3f(x, y - p, 0.0f);
        glColor4f(0.05f, 0.02f, 0.02f, alphaBase); glVertex3f(x + l, y - p, 0.0f);
        glColor4f(0.05f, 0.02f, 0.02f, alphaTopo); glVertex3f(x + l, y - p, h);
        glColor4f(0.05f, 0.02f, 0.02f, alphaTopo); glVertex3f(x, y - p, h);
        // Esquerda
        glColor4f(0.05f, 0.02f, 0.02f, alphaBase); glVertex3f(x, y, 0.0f);
        glColor4f(0.05f, 0.02f, 0.02f, alphaBase); glVertex3f(x, y - p, 0.0f);
        glColor4f(0.05f, 0.02f, 0.02f, alphaTopo); glVertex3f(x, y - p, h);
        glColor4f(0.05f, 0.02f, 0.02f, alphaTopo); glVertex3f(x, y, h);
        // Direita
        glColor4f(0.05f, 0.02f, 0.02f, alphaBase); glVertex3f(x + l, y, 0.0f);
        glColor4f(0.05f, 0.02f, 0.02f, alphaBase); glVertex3f(x + l, y - p, 0.0f);
        glColor4f(0.05f, 0.02f, 0.02f, alphaTopo); glVertex3f(x + l, y - p, h);
        glColor4f(0.05f, 0.02f, 0.02f, alphaTopo); glVertex3f(x + l, y, h);
    glEnd();

    glPopAttrib(); // Restaura tudo ao normal
}

#endif // DESENHA_CORPO_PREDIO_H