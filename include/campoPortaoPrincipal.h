#ifndef CAMPO_PORTAO_PRINCIPAL_H
#define CAMPO_PORTAO_PRINCIPAL_H

#include "dependencias.h"
#include "campoConstantes.h"

extern void desenhaInsigniaAlemanha(float tamanho);

// ====================================================================
// PORTÃO PRINCIPAL DE FERRO 
// ====================================================================
inline void desenhaPortaoPrincipalCampo(float centroX, float yParede, float meiaLarguraGate) {
    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_LINE_BIT);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);

    float espessuraPilar = CAMPO_ESPESSURA_MURO * 1.8f; 
    float larguraPilar = 2.8f;
    float altPilar = CAMPO_ALTURA_MURO + 1.6f;
    float xEsq = centroX - meiaLarguraGate;
    float xDir = centroX + meiaLarguraGate;

    auto desenhaPilarSugerido = [&](float xCentro) {
        float px0 = xCentro - larguraPilar * 0.5f;
        float px1 = xCentro + larguraPilar * 0.5f;
        float py0 = yParede - espessuraPilar * 0.5f;
        float py1 = yParede + espessuraPilar * 0.5f;

        // Cor escura sólida
        glColor3f(0.08f, 0.08f, 0.09f);
        glBegin(GL_QUADS);
            // Frente (-Y)
            glNormal3f(0.0f, -1.0f, 0.0f);
            glVertex3f(px0, py0, 0.0f); glVertex3f(px1, py0, 0.0f);
            glVertex3f(px1, py0, altPilar); glVertex3f(px0, py0, altPilar);
            
            // Trás (+Y)
            glNormal3f(0.0f, 1.0f, 0.0f);
            glVertex3f(px0, py1, 0.0f); glVertex3f(px1, py1, 0.0f);
            glVertex3f(px1, py1, altPilar); glVertex3f(px0, py1, altPilar);
            
            // Esquerda (-X)
            glNormal3f(-1.0f, 0.0f, 0.0f);
            glVertex3f(px0, py0, 0.0f); glVertex3f(px0, py1, 0.0f);
            glVertex3f(px0, py1, altPilar); glVertex3f(px0, py0, altPilar);
            
            // Direita (+X)
            glNormal3f(1.0f, 0.0f, 0.0f);
            glVertex3f(px1, py0, 0.0f); glVertex3f(px1, py1, 0.0f);
            glVertex3f(px1, py1, altPilar); glVertex3f(px1, py0, altPilar);
            
            // Topo (+Z)
            glNormal3f(0.0f, 0.0f, 1.0f);
            glVertex3f(px0, py0, altPilar); glVertex3f(px1, py0, altPilar);
            glVertex3f(px1, py1, altPilar); glVertex3f(px0, py1, altPilar);
        glEnd();
    };

    desenhaPilarSugerido(xEsq);
    desenhaPilarSugerido(xDir);

    float xPortaoEsq = xEsq + larguraPilar * 0.5f;
    float xPortaoDir = xDir - larguraPilar * 0.5f;
    float larguraTotalPortao = xPortaoDir - xPortaoEsq;
    float meiaLarguraPortao = larguraTotalPortao * 0.5f;
    float zPortaoTopo = altPilar - 1.1f;
    float meioPortaoX = centroX;

    // FOLHA 1: NORMAL E FECHADA (Lado esquerdo)
    float espessuraPortao = 0.15f;
    glColor3f(0.07f, 0.07f, 0.08f);
    glBegin(GL_QUADS);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(xPortaoEsq, yParede - espessuraPortao*0.5f, 0.0f);
        glVertex3f(meioPortaoX, yParede - espessuraPortao*0.5f, 0.0f);
        glVertex3f(meioPortaoX, yParede - espessuraPortao*0.5f, zPortaoTopo);
        glVertex3f(xPortaoEsq, yParede - espessuraPortao*0.5f, zPortaoTopo);

        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(xPortaoEsq, yParede + espessuraPortao*0.5f, 0.0f);
        glVertex3f(meioPortaoX, yParede + espessuraPortao*0.5f, 0.0f);
        glVertex3f(meioPortaoX, yParede + espessuraPortao*0.5f, zPortaoTopo);
        glVertex3f(xPortaoEsq, yParede + espessuraPortao*0.5f, zPortaoTopo);

        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(xPortaoEsq, yParede - espessuraPortao*0.5f, zPortaoTopo);
        glVertex3f(meioPortaoX, yParede - espessuraPortao*0.5f, zPortaoTopo);
        glVertex3f(meioPortaoX, yParede + espessuraPortao*0.5f, zPortaoTopo);
        glVertex3f(xPortaoEsq, yParede + espessuraPortao*0.5f, zPortaoTopo);
    glEnd();

    // FOLHA 2: 100% CAÍDA NO CHÃO (Sem rotação de matriz para garantir normais limpas)
    float hFolha = zPortaoTopo;
    float wFolha = meiaLarguraPortao;
    float thFolha = 0.12f;
    float posXFolha = meioPortaoX + meiaLarguraPortao * 0.5f;
    float posYInicio = yParede + 1.2f;

    glColor3f(0.07f, 0.07f, 0.08f);
    glBegin(GL_QUADS);
        // Face voltada para cima (+Z no mundo)
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(posXFolha - wFolha*0.5f, posYInicio,          thFolha);
        glVertex3f(posXFolha + wFolha*0.5f, posYInicio,          thFolha);
        glVertex3f(posXFolha + wFolha*0.5f, posYInicio + hFolha, thFolha);
        glVertex3f(posXFolha - wFolha*0.5f, posYInicio + hFolha, thFolha);

        // Laterais
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(posXFolha - wFolha*0.5f, posYInicio, 0.0f);
        glVertex3f(posXFolha + wFolha*0.5f, posYInicio, 0.0f);
        glVertex3f(posXFolha + wFolha*0.5f, posYInicio, thFolha);
        glVertex3f(posXFolha - wFolha*0.5f, posYInicio, thFolha);

        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(posXFolha - wFolha*0.5f, posYInicio + hFolha, 0.0f);
        glVertex3f(posXFolha + wFolha*0.5f, posYInicio + hFolha, 0.0f);
        glVertex3f(posXFolha + wFolha*0.5f, posYInicio + hFolha, thFolha);
        glVertex3f(posXFolha - wFolha*0.5f, posYInicio + hFolha, thFolha);
    glEnd();

    // Insígnias nos pilares
    auto desenhaInsigniaNoPilar = [&](float xCentro) {
        glPushMatrix();
        glTranslatef(xCentro, yParede - (espessuraPilar * 0.5f) - 0.01f, altPilar * 0.55f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        desenhaInsigniaAlemanha(larguraPilar * 0.8f);
        glPopMatrix();
    };
    desenhaInsigniaNoPilar(xEsq);
    desenhaInsigniaNoPilar(xDir);
    
    glPopAttrib();
}

#endif // CAMPO_PORTAO_PRINCIPAL_H