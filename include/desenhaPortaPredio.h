#ifndef DESENHA_PORTA_PREDIO_H
#define DESENHA_PORTA_PREDIO_H

#include "dependencias.h"
#include "todasTexturas.h"
#include "desenhaPrimitivasPredios.h"

// Porta (Estilo Clássico / Histórico)
inline void desenhaPortaPredio(
    float centroX,
    float y,
    float largura,
    float altura,
    float corPorta[3],
    float corMoldura[3]
) {
    float folga = largura * 0.12f + 0.04f;

    // ==========================================
    // 1. MOLDURA EXTERNA (CIMENTO)
    // ==========================================
    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[5]);
    glColor3f(0.9647f, 0.9059f, 0.7922f); // Tom bege claro (246, 231, 202)

    float m0x = centroX - largura * 0.5f - folga;
    float m1x = centroX + largura * 0.5f + folga;
    float my0 = y + 0.01f;
    float my1 = y + 0.04f;
    float mz0 = altura; // Começa no topo da porta: só existe acima dela, como um radiê
    float mz1 = altura + folga;

    glBegin(GL_QUADS);
        // Frente
        glTexCoord2f(0.0f, 0.0f); glVertex3f(m0x, my0, mz0);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(m1x, my0, mz0);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(m1x, my0, mz1);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(m0x, my0, mz1);
        // Topo
        glTexCoord2f(0.0f, 0.0f); glVertex3f(m0x, my0, mz1);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(m1x, my0, mz1);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(m1x, my1, mz1);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(m0x, my1, mz1);
        // Lateral Esquerda
        glTexCoord2f(0.0f, 0.0f); glVertex3f(m0x, my0, mz0);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(m0x, my1, mz0);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(m0x, my1, mz1);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(m0x, my0, mz1);
        // Lateral Direita
        glTexCoord2f(0.0f, 0.0f); glVertex3f(m1x, my1, mz0);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(m1x, my0, mz0);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(m1x, my0, mz1);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(m1x, my1, mz1);
    glEnd();
    glPopAttrib();


    // ==========================================
    // 2. FOLHAS DA PORTA, ALMOFADAS E FORRA (MADEIRA)
    // ==========================================
    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[12]); 
    
    float p0x = centroX - largura * 0.5f;
    float p1x = centroX + largura * 0.5f;
    float py = y + 0.025f;

    // Fundo plano da porta
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(p0x, py, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(p1x, py, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(p1x, py, altura);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(p0x, py, altura);
    glEnd();

    // Relevos (3 retângulos por folha)
    float largFolha = largura * 0.5f;
    float mX = largFolha * 0.16f;
    float mZ = altura * 0.05f;
    float hRect = (altura - 4.0f * mZ) / 3.0f;
    float pyRelevo = py + 0.008f;

    for(int folha = 0; folha < 2; folha++) {
        float f0x = (folha == 0) ? p0x : centroX;
        float rx0 = f0x + mX;
        float rx1 = f0x + largFolha - mX;

        for(int i = 0; i < 3; i++) {
            float rz0 = mZ + i * (hRect + mZ);
            float rz1 = rz0 + hRect;

            // Face frontal texturizada do relevo
            glColor3f(0.25f, 0.25f, 0.25f);
            glBegin(GL_QUADS);
                glTexCoord2f(0.0f, 0.0f); glVertex3f(rx0, pyRelevo, rz0);
                glTexCoord2f(1.0f, 0.0f); glVertex3f(rx1, pyRelevo, rz0);
                glTexCoord2f(1.0f, 1.0f); glVertex3f(rx1, pyRelevo, rz1);
                glTexCoord2f(0.0f, 1.0f); glVertex3f(rx0, pyRelevo, rz1);
            glEnd();

            // Bordas sólidas (escurecidas para dar profundidade ao chanfro)
            glDisable(GL_TEXTURE_2D);
            glColor3f(corPorta[0] * 0.5f, corPorta[1] * 0.5f, corPorta[2] * 0.5f);
            glBegin(GL_QUADS);
                // Inferior
                glVertex3f(rx0, py, rz0); glVertex3f(rx1, py, rz0);
                glVertex3f(rx1, pyRelevo, rz0); glVertex3f(rx0, pyRelevo, rz0);
                // Superior
                glVertex3f(rx0, pyRelevo, rz1); glVertex3f(rx1, pyRelevo, rz1);
                glVertex3f(rx1, py, rz1); glVertex3f(rx0, py, rz1);
                // Esquerda
                glVertex3f(rx0, py, rz0); glVertex3f(rx0, pyRelevo, rz0);
                glVertex3f(rx0, pyRelevo, rz1); glVertex3f(rx0, py, rz1);
                // Direita
                glVertex3f(rx1, pyRelevo, rz0); glVertex3f(rx1, py, rz0);
                glVertex3f(rx1, py, rz1); glVertex3f(rx1, pyRelevo, rz1);
            glEnd();
            glEnable(GL_TEXTURE_2D); // Liga a textura de volta pro próximo retângulo
        }
    }

    // Forra central texturizada
    glColor3f(0.2f, 0.2f, 0.2f);
    float wForra = largura * 0.06f;
    float fx0 = centroX - wForra * 0.4f;
    float fx1 = centroX + wForra * 0.6f;
    float fy0 = py;
    float fy1 = py + 0.012f;

    glBegin(GL_QUADS);
        // Frente da forra
        glTexCoord2f(0.0f, 0.0f); glVertex3f(fx0, fy1, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(fx1, fy1, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(fx1, fy1, altura);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(fx0, fy1, altura);
        
        // Lateral esquerda
        glTexCoord2f(0.0f, 0.0f); glVertex3f(fx0, fy0, 0.0f);
        glTexCoord2f(0.1f, 0.0f); glVertex3f(fx0, fy1, 0.0f);
        glTexCoord2f(0.1f, 1.0f); glVertex3f(fx0, fy1, altura);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(fx0, fy0, altura);

        // Lateral direita
        glTexCoord2f(0.0f, 0.0f); glVertex3f(fx1, fy1, 0.0f);
        glTexCoord2f(0.1f, 0.0f); glVertex3f(fx1, fy0, 0.0f);
        glTexCoord2f(0.1f, 1.0f); glVertex3f(fx1, fy0, altura);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(fx1, fy1, altura);
    glEnd();
    glPopAttrib();


    // ==========================================
    // 3. MAÇANETA E FERRAGENS (COR SÓLIDA)
    // ==========================================
    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT);
    glDisable(GL_TEXTURE_2D); 
    glColor3f(0.15f, 0.15f, 0.15f); // Metal escuro

    float mx = centroX + wForra * 0.8f; 
    float mz = altura * 0.45f;
    float baseSizeX = 0.035f;
    float baseSizeZ = 0.12f;
    
    // Espelho da fechadura na base
    desenhaPrismaPredio(mx, mx + baseSizeX, py, py + 0.015f, mz, mz + baseSizeZ);
                        
    // O pegador 3D
    desenhaPrismaPredio(
        mx + baseSizeX * 0.25f, mx + baseSizeX * 0.75f, 
        py + 0.015f, py + 0.055f, 
        mz + baseSizeZ * 0.3f, mz + baseSizeZ * 0.7f
    );

    glPopAttrib();
}

#endif // DESENHA_PORTA_PREDIO_H
