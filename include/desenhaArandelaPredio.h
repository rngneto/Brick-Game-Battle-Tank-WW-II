#ifndef DESENHA_ARANDELA_PREDIO_H
#define DESENHA_ARANDELA_PREDIO_H

#include "dependencias.h"
#include "todasTexturas.h"
#include "desenhaPrimitivasPredios.h"

// Arandela simples: suporte de parede, braço curvo simplificado e lanterna.
inline void desenhaArandelaPredio(float centroX, float paredeY,
                                  float centroZ, float escala = 1.0f) {
    const float preto = 0.08f;
    const float saliencia = 0.055f * escala;
    const float raioSuporte = 0.115f * escala;
    const float raioBraco = 0.025f * escala;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT);
    glDisable(GL_TEXTURE_2D);

    // Disco circular preso à parede.
    glColor3f(preto, preto, preto);
    glPushMatrix();
        glTranslatef(centroX, paredeY + 0.012f, centroZ + 0.18f * escala);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        desenhaCilindroPredio(raioSuporte, saliencia, 20);
    glPopMatrix();

    // Braço saindo da parede.
    glPushMatrix();
        glTranslatef(centroX, paredeY + saliencia, centroZ + 0.18f * escala);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        desenhaCilindroPredio(raioBraco, 0.18f * escala, 14);
    glPopMatrix();

    // Trecho inclinado para baixo, simulando a curva do braço.
    glPushMatrix();
        glTranslatef(centroX, paredeY + saliencia + 0.17f * escala,
                     centroZ + 0.18f * escala);
        glRotatef(35.0f, 1.0f, 0.0f, 0.0f);
        desenhaCilindroPredio(raioBraco, 0.15f * escala, 14);
    glPopMatrix();

    float yLanterna = paredeY + 0.29f * escala;
    float largura = 0.20f * escala;
    float profundidade = 0.15f * escala;
    float altura = 0.28f * escala;
    float zBase = centroZ - altura * 0.5f;

    // ========================================================================
    // CORPO LUMINOSO COM TEXTURA DE VIDRO (ID 26)
    // ========================================================================
    float x0 = centroX - largura * 0.5f;
    float x1 = centroX + largura * 0.5f;
    float y0 = yLanterna - profundidade * 0.5f;
    float y1 = yLanterna + profundidade * 0.5f;

    // Salva os estados atuais para isolar a textura da arandela
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[30]); // Textura de vidro 2
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    
    // Cor branca neutra para não alterar as cores originais da textura do vidro
    glColor3f(0.92f, 0.90f, 0.72f);

    glBegin(GL_QUADS);
        // Face Frontal
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x0, y0, zBase);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x1, y0, zBase);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x1, y0, zBase + altura);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x0, y0, zBase + altura);

        // Face Traseira
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, y1, zBase);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x0, y1, zBase);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x0, y1, zBase + altura);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x1, y1, zBase + altura);

        // Face Esquerda
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x0, y1, zBase);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x0, y0, zBase);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x0, y0, zBase + altura);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x0, y1, zBase + altura);

        // Face Direita
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, y0, zBase);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x1, y1, zBase);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x1, y1, zBase + altura);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x1, y0, zBase + altura);
    glEnd();

    // Restaura os estados anteriores do OpenGL
    glPopAttrib();

    // Molduras verticais pretas nos quatro cantos.
    glColor3f(preto, preto, preto);
    float esp = 0.018f * escala;
    for (int ix = -1; ix <= 1; ix += 2) {
        for (int iy = -1; iy <= 1; iy += 2) {
            float cx = centroX + ix * (largura * 0.5f - esp * 0.5f);
            float cy = yLanterna + iy * (profundidade * 0.5f - esp * 0.5f);
            desenhaPrismaPredio(cx - esp * 0.5f, cx + esp * 0.5f,
                               cy - esp * 0.5f, cy + esp * 0.5f,
                               zBase, zBase + altura);
        }
    }

    // Base e aro superior.
    desenhaPrismaPredio(
        centroX - largura * 0.56f, centroX + largura * 0.56f,
        yLanterna - profundidade * 0.56f, yLanterna + profundidade * 0.56f,
        zBase - 0.025f * escala, zBase
    );
    desenhaPrismaPredio(
        centroX - largura * 0.56f, centroX + largura * 0.56f,
        yLanterna - profundidade * 0.56f, yLanterna + profundidade * 0.56f,
        zBase + altura, zBase + altura + 0.025f * escala
    );

    // Pequeno telhado piramidal da lanterna.
    float zTampa = zBase + altura + 0.025f * escala;
    float zPico = zTampa + 0.12f * escala;
    glBegin(GL_TRIANGLES);
        glVertex3f(centroX - largura * 0.68f, yLanterna - profundidade * 0.68f, zTampa);
        glVertex3f(centroX + largura * 0.68f, yLanterna - profundidade * 0.68f, zTampa);
        glVertex3f(centroX, yLanterna, zPico);

        glVertex3f(centroX + largura * 0.68f, yLanterna - profundidade * 0.68f, zTampa);
        glVertex3f(centroX + largura * 0.68f, yLanterna + profundidade * 0.68f, zTampa);
        glVertex3f(centroX, yLanterna, zPico);

        glVertex3f(centroX + largura * 0.68f, yLanterna + profundidade * 0.68f, zTampa);
        glVertex3f(centroX - largura * 0.68f, yLanterna + profundidade * 0.68f, zTampa);
        glVertex3f(centroX, yLanterna, zPico);

        glVertex3f(centroX - largura * 0.68f, yLanterna + profundidade * 0.68f, zTampa);
        glVertex3f(centroX - largura * 0.68f, yLanterna - profundidade * 0.68f, zTampa);
        glVertex3f(centroX, yLanterna, zPico);
    glEnd();

    glPopAttrib();
}

#endif // DESENHA_ARANDELA_PREDIO_H
