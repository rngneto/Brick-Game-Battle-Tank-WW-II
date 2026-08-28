#ifndef DESENHA_ESCADA_E_PORTA_PREDIO_H
#define DESENHA_ESCADA_E_PORTA_PREDIO_H

#include "dependencias.h"
#include "todasTexturas.h"
#include "desenhaPortaPredio.h"
#include "desenhaArandelaPredio.h"

// ========================================================================
// PORTA E TRÊS DEGRAUS TRIDIMENSIONAIS DE CIMENTO
// ========================================================================
inline void desenhaEscadaEPortaPredio(float x, float y, float l,
                                       float larguraPorta, float alturaPorta,
                                       int quantidadeDegraus, float alturaDegrau,
                                       float alturaTotalEscada) {
    // Tom de pedra/cimento claro para escadinhas e peitoris
    float rPedra = 0.62f, gPedra = 0.58f, bPedra = 0.50f;

    float px = x + l * 0.5f;

    float corPorta[3]   = { 0.32f, 0.18f, 0.09f };
    float corMoldura[3] = { rPedra, gPedra, bPedra };

    float profundidadeDegrau = 0.16f;
    float larguraBase = larguraPorta + 0.42f;

    glColor3f(rPedra, gPedra, bPedra);

    // Ativa a textura de cimento nos degraus
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[4]); // Cimento
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor3f(0.8431f, 0.7412f, 0.6118f); // Tom bege (215, 189, 156)

    for (int i = 0; i < quantidadeDegraus; ++i) {
        float recuoLateral = i * 0.045f;
        float larguraAtual = larguraBase - recuoLateral * 2.0f;
        float profundidadeAtual = profundidadeDegrau * (quantidadeDegraus - i);
        float alturaAtual = alturaDegrau * (i + 1);
        float alturaAnterior = alturaDegrau * i;

        float x0 = px - larguraAtual * 0.5f;
        float x1 = px + larguraAtual * 0.5f;
        float y0 = y;
        float y1 = y + profundidadeAtual;
        float z0 = alturaAnterior;
        float z1 = alturaAtual;

        // Desenha as faces do degrau com coordenadas de textura
        glBegin(GL_QUADS);
            // Frente
            glTexCoord2f(0.0f, 0.0f); glVertex3f(x0, y1, z0);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(x1, y1, z0);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(x1, y1, z1);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(x0, y1, z1);
            // Topo
            glTexCoord2f(0.0f, 0.0f); glVertex3f(x0, y0, z1);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(x1, y0, z1);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(x1, y1, z1);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(x0, y1, z1);
            // Lateral esquerda
            glTexCoord2f(0.0f, 0.0f); glVertex3f(x0, y0, z0);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(x0, y1, z0);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(x0, y1, z1);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(x0, y0, z1);
            // Lateral direita
            glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, y1, z0);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(x1, y0, z0);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(x1, y0, z1);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(x1, y1, z1);
        glEnd();
    }
    glPopAttrib();

    // A porta começa exatamente sobre o terceiro degrau.
    glPushMatrix();
        glTranslatef(0.0f, 0.0f, alturaTotalEscada);
        desenhaPortaPredio(px, y + 0.006f, larguraPorta, alturaPorta,
                     corPorta, corMoldura);
    glPopMatrix();

    // Duas arandelas simples, uma de cada lado da porta.
    float afastamentoArandela = larguraPorta * 0.95f;
    float zArandela = alturaTotalEscada + alturaPorta * 0.68f;
    float escalaArandela = (l < 6.0f) ? 0.75f : 0.90f;

    desenhaArandelaPredio(px - afastamentoArandela, y,
                         zArandela, escalaArandela);
    desenhaArandelaPredio(px + afastamentoArandela, y,
                         zArandela, escalaArandela);
}

#endif // DESENHA_ESCADA_E_PORTA_PREDIO_H
