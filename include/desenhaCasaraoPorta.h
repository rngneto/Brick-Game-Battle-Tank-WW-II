#ifndef DESENHA_CASARAO_PORTA_H
#define DESENHA_CASARAO_PORTA_H

#include <cmath>
#include "dependencias.h"
#include "prediosComuns.h"
#include "tanqueJogador.h"

// ============================================================================
// NOVA PORTA CLÁSSICA (Idêntica à do Prédio - 6 Painéis em Relevo e Batente)
// ============================================================================
inline void desenhaPorta(
    float centroX,
    float y,
    float largura,
    float altura,
    float corPorta[3],
    float corMoldura[3]
) {
    float folga = largura * 0.12f + 0.06f;

    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);

    // 1. BATENTE SUPERIOR (Bloco de Cimento/Pedra idêntico à imagem de referência)
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[6]); // Textura Cimento
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor3f(0.32f, 0.32f, 0.32f); // Cimento escurecido para a noite (era 0.7f)
    
    float altBatente = altura * 0.12f; 
    float avancoBatente = 0.04f; 
    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(centroX - largura * 0.5f - folga * 1.2f, y + 0.015f + avancoBatente, altura);
        glTexCoord2f(2.0f, 0.0f); glVertex3f(centroX + largura * 0.5f + folga * 1.2f, y + 0.015f + avancoBatente, altura);
        glTexCoord2f(2.0f, 1.0f); glVertex3f(centroX + largura * 0.5f + folga * 1.2f, y + 0.015f + avancoBatente, altura + altBatente);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(centroX - largura * 0.5f - folga * 1.2f, y + 0.015f + avancoBatente, altura + altBatente);
    glEnd();

    // 2. MOLDURA LATERAL (Madeira)
    glBindTexture(GL_TEXTURE_2D, id_texturas[5]); // Textura Madeira
    glColor3f(corPorta[0] * 0.7f, corPorta[1] * 0.7f, corPorta[2] * 0.7f); // Madeira escura para contraste
    glBegin(GL_QUADS);
        // Lado Esquerdo
        glTexCoord2f(0.0f, 0.0f); glVertex3f(centroX - largura * 0.5f - folga, y + 0.015f, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(centroX - largura * 0.5f, y + 0.015f, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(centroX - largura * 0.5f, y + 0.015f, altura);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(centroX - largura * 0.5f - folga, y + 0.015f, altura);
        // Lado Direito
        glTexCoord2f(0.0f, 0.0f); glVertex3f(centroX + largura * 0.5f, y + 0.015f, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(centroX + largura * 0.5f + folga, y + 0.015f, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(centroX + largura * 0.5f + folga, y + 0.015f, altura);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(centroX + largura * 0.5f, y + 0.015f, altura);
    glEnd();

    // 3. FUNDO DA PORTA (As duas folhas de madeira base)
    glColor3f(corPorta[0] * 0.5f, corPorta[1] * 0.5f, corPorta[2] * 0.5f); // Fundo bem escuro pra destacar o relevo
    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(centroX - largura * 0.5f, y + 0.02f, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(centroX + largura * 0.5f, y + 0.02f, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(centroX + largura * 0.5f, y + 0.02f, altura);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(centroX - largura * 0.5f, y + 0.02f, altura);
    glEnd();

    // 4. AS 6 PLAQUINHAS EM RELEVO 3D (Madeira Clara)
    glColor3f(corPorta[0] * 0.95f, corPorta[1] * 0.95f, corPorta[2] * 0.95f);
    float largPainel = largura * 0.38f;
    float altPainel = altura * 0.28f;
    float gapX = largura * 0.06f; // Distância do centro
    float gapZ = altura * 0.04f;  // Distância vertical entre painéis
    float startZ = gapZ * 1.5f;   // Distância do chão

    glBegin(GL_QUADS);
    for (int i = 0; i < 3; ++i) {
        float z0 = startZ + i * (altPainel + gapZ);
        float z1 = z0 + altPainel;

        // Painel Esquerdo
        float xEsq0 = centroX - gapX * 0.5f - largPainel;
        float xEsq1 = centroX - gapX * 0.5f;
        glTexCoord2f(0.0f, 0.0f); glVertex3f(xEsq0, y + 0.026f, z0); // 0.026f: Salta p/ frente do fundo
        glTexCoord2f(1.0f, 0.0f); glVertex3f(xEsq1, y + 0.026f, z0);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(xEsq1, y + 0.026f, z1);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(xEsq0, y + 0.026f, z1);

        // Painel Direito
        float xDir0 = centroX + gapX * 0.5f;
        float xDir1 = centroX + gapX * 0.5f + largPainel;
        glTexCoord2f(0.0f, 0.0f); glVertex3f(xDir0, y + 0.026f, z0);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(xDir1, y + 0.026f, z0);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(xDir1, y + 0.026f, z1);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(xDir0, y + 0.026f, z1);
    }
    glEnd();

    // 5. DIVISÓRIA CENTRAL (Fenda escura dividindo as portas)
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.1f, 0.05f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex3f(centroX, y + 0.027f, 0.0f);
        glVertex3f(centroX, y + 0.027f, altura);
    glEnd();

    // 6. PUXADOR VERTICAL METÁLICO (Central)
    float largMacaneta = 0.015f;
    float altMacaneta = altura * 0.12f;
    float zMacaneta0 = altura * 0.45f;
    float zMacaneta1 = zMacaneta0 + altMacaneta;
    glColor3f(0.2f, 0.2f, 0.2f); // Chumbo / Metal
    
    glBegin(GL_QUADS);
        glVertex3f(centroX - largMacaneta, y + 0.035f, zMacaneta0); // Salta na frente dos painéis
        glVertex3f(centroX + largMacaneta, y + 0.035f, zMacaneta0);
        glVertex3f(centroX + largMacaneta, y + 0.035f, zMacaneta1);
        glVertex3f(centroX - largMacaneta, y + 0.035f, zMacaneta1);
    glEnd();

    glPopAttrib();
}

#endif // DESENHA_CASARAO_PORTA_H
