#ifndef CAMPO_MUROS_H
#define CAMPO_MUROS_H

#include "dependencias.h"
#include "todasTexturas.h"
#include "campoConstantes.h"
#include "campoPortaoPrincipal.h" 

inline void desenhaArameFarpado(float x1, float y1, float x2, float y2, float zTopo) {
    glDisable(GL_LIGHTING);

    float dx = x2 - x1, dy = y2 - y1;
    float comprimento = std::sqrt(dx * dx + dy * dy);
    if (comprimento < 0.0001f) return;
    float ux = dx / comprimento, uy = dy / comprimento;

    int numSegmentos = (int)(comprimento / 1.2f);
    if (numSegmentos < 2) numSegmentos = 2;
    float alturaArame = 0.9f;

    glColor3f(0.15f, 0.15f, 0.15f);
    glLineWidth(1.4f);
    glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= numSegmentos; ++i) {
            float t = (float)i / numSegmentos;
            float px = x1 + t * dx, py = y1 + t * dy;
            float zig = (i % 2 == 0) ? 0.0f : 0.12f;
            glVertex3f(px, py, zTopo + alturaArame + zig);
        }
    glEnd();

    float nx = -uy, ny = ux;
    float espinho = 0.28f;
    glBegin(GL_LINES);
        for (int i = 0; i < numSegmentos; ++i) {
            float t = (float)i / numSegmentos;
            float px = x1 + t * dx, py = y1 + t * dy;
            float z = zTopo + alturaArame;

            glVertex3f(px, py, z);
            glVertex3f(px + nx * espinho, py + ny * espinho, z + 0.15f);

            glVertex3f(px, py, z);
            glVertex3f(px - nx * espinho, py - ny * espinho, z + 0.15f);
        }
    glEnd();

    glLineWidth(1.0f);
    glEnable(GL_LIGHTING);
}

// ====================================================================
// 1. SEGMENTO DE MURO TEXTURIZADO (COM NORMAIS EXPLÍCITAS)
// ====================================================================
inline void desenhaSegmentoMuroCampo(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1, dy = y2 - y1;
    float comprimento = sqrtf(dx * dx + dy * dy);

    if (comprimento < 0.0001f) return;
    
    // Vetor unitário apontando lateralmente para a face frontal
    float unx = -dy / comprimento;
    float uny =  dx / comprimento;

    // Vetor unitário apontando ao longo do comprimento do muro
    float udx = dx / comprimento;
    float udy = dy / comprimento;

    float nx = unx * (CAMPO_ESPESSURA_MURO * 0.5f);
    float ny = uny * (CAMPO_ESPESSURA_MURO * 0.5f);

    float repX = comprimento / 4.0f; 
    float repY = CAMPO_ALTURA_MURO / 4.0f;
    float repZ = CAMPO_ESPESSURA_MURO / 4.0f;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE); 
    
    glBindTexture(GL_TEXTURE_2D, id_texturas[33]); 
    glColor3f(0.25f, 0.25f, 0.25f);

    glBegin(GL_QUADS);
        // Face Frontal (+Normal)
        glNormal3f(unx, uny, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1 + nx, y1 + ny, 0.0f);
        glTexCoord2f(repX, 0.0f); glVertex3f(x2 + nx, y2 + ny, 0.0f);
        glTexCoord2f(repX, repY); glVertex3f(x2 + nx, y2 + ny, CAMPO_ALTURA_MURO);
        glTexCoord2f(0.0f, repY); glVertex3f(x1 + nx, y1 + ny, CAMPO_ALTURA_MURO);

        // Face Traseira (-Normal)
        glNormal3f(-unx, -uny, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x2 - nx, y2 - ny, 0.0f);
        glTexCoord2f(repX, 0.0f); glVertex3f(x1 - nx, y1 - ny, 0.0f);
        glTexCoord2f(repX, repY); glVertex3f(x1 - nx, y1 - ny, CAMPO_ALTURA_MURO);
        glTexCoord2f(0.0f, repY); glVertex3f(x2 - nx, y2 - ny, CAMPO_ALTURA_MURO);

        // Topo (+Z)
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1 + nx, y1 + ny, CAMPO_ALTURA_MURO);
        glTexCoord2f(repX, 0.0f); glVertex3f(x2 + nx, y2 + ny, CAMPO_ALTURA_MURO);
        glTexCoord2f(repX, repZ); glVertex3f(x2 - nx, y2 - ny, CAMPO_ALTURA_MURO);
        glTexCoord2f(0.0f, repZ); glVertex3f(x1 - nx, y1 - ny, CAMPO_ALTURA_MURO);

        // Borda Esquerda (-Direção do muro)
        glNormal3f(-udx, -udy, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1 - nx, y1 - ny, 0.0f);
        glTexCoord2f(repZ, 0.0f); glVertex3f(x1 + nx, y1 + ny, 0.0f);
        glTexCoord2f(repZ, repY); glVertex3f(x1 + nx, y1 + ny, CAMPO_ALTURA_MURO);
        glTexCoord2f(0.0f, repY); glVertex3f(x1 - nx, y1 - ny, CAMPO_ALTURA_MURO);

        // Borda Direita (+Direção do muro)
        glNormal3f(udx, udy, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x2 + nx, y2 + ny, 0.0f);
        glTexCoord2f(repZ, 0.0f); glVertex3f(x2 - nx, y2 - ny, 0.0f);
        glTexCoord2f(repZ, repY); glVertex3f(x2 - nx, y2 - ny, CAMPO_ALTURA_MURO);
        glTexCoord2f(0.0f, repY); glVertex3f(x2 + nx, y2 + ny, CAMPO_ALTURA_MURO);
    glEnd();
    glPopAttrib();

    desenhaArameFarpado(x1, y1, x2, y2, CAMPO_ALTURA_MURO);
}

// ====================================================================
// 2. PILARES DE CANTO DOS MUROS (COM NORMAIS EXPLÍCITAS)
// ====================================================================
inline void desenhaPilarDeCantoCampo(float x, float y) {
    float hPilar = CAMPO_ALTURA_MURO + 0.5f;
    float r = CAMPO_ESPESSURA_MURO * 0.65f;

    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE); 

    glBindTexture(GL_TEXTURE_2D, id_texturas[5]); 
    glColor3f(0.40f, 0.40f, 0.43f); 

    float repX = 1.0f;
    float repY = 2.0f;

    glBegin(GL_QUADS);
        // Face Traseira (-Y)
        glNormal3f(0.0f, -1.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x - r, y - r, -0.05f);
        glTexCoord2f(repX, 0.0f); glVertex3f(x + r, y - r, -0.05f);
        glTexCoord2f(repX, repY); glVertex3f(x + r, y - r, hPilar);
        glTexCoord2f(0.0f, repY); glVertex3f(x - r, y - r, hPilar);

        // Face Frontal (+Y)
        glNormal3f(0.0f, 1.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x - r, y + r, -0.05f);
        glTexCoord2f(repX, 0.0f); glVertex3f(x + r, y + r, -0.05f);
        glTexCoord2f(repX, repY); glVertex3f(x + r, y + r, hPilar);
        glTexCoord2f(0.0f, repY); glVertex3f(x - r, y + r, hPilar);

        // Face Esquerda (-X)
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x - r, y - r, -0.05f);
        glTexCoord2f(repX, 0.0f); glVertex3f(x - r, y + r, -0.05f);
        glTexCoord2f(repX, repY); glVertex3f(x - r, y + r, hPilar);
        glTexCoord2f(0.0f, repY); glVertex3f(x - r, y - r, hPilar);

        // Face Direita (+X)
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x + r, y - r, -0.05f);
        glTexCoord2f(repX, 0.0f); glVertex3f(x + r, y + r, -0.05f);
        glTexCoord2f(repX, repY); glVertex3f(x + r, y + r, hPilar);
        glTexCoord2f(0.0f, repY); glVertex3f(x + r, y - r, hPilar);

        // Topo (+Z)
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x - r, y - r, hPilar);
        glTexCoord2f(repX, 0.0f); glVertex3f(x + r, y - r, hPilar);
        glTexCoord2f(repX, repX); glVertex3f(x + r, y + r, hPilar);
        glTexCoord2f(0.0f, repX); glVertex3f(x - r, y + r, hPilar);
    glEnd();
    
    glPopAttrib();
}

// ====================================================================
// 3. MONTAGEM COMPLETA DOS MUROS 
// ====================================================================
inline void desenhaMurosCampo() {
    float xE = -(CAMPO_MEIA_LARGURA_X + CAMPO_ESPESSURA_MURO * 0.5f);
    float xD =  (CAMPO_MEIA_LARGURA_X + CAMPO_ESPESSURA_MURO * 0.5f);
    float yI = -(CAMPO_MEIA_PROFUNDIDADE_Y + CAMPO_ESPESSURA_MURO * 0.5f);
    float yS =  (CAMPO_MEIA_PROFUNDIDADE_Y + CAMPO_ESPESSURA_MURO * 0.5f);
    float meiaAberturaPortao = CAMPO_MEIA_LARGURA_RUA_CENTRAL;

    // Segmentos do Muro
    desenhaSegmentoMuroCampo(xE, yI, xD, yI);                          
    desenhaSegmentoMuroCampo(xE, yI, xE, yS);                          
    desenhaSegmentoMuroCampo(xD, yI, xD, yS);                          
    desenhaSegmentoMuroCampo(xE, yS, -meiaAberturaPortao, yS);         
    desenhaSegmentoMuroCampo(meiaAberturaPortao, yS, xD, yS);          

    // O Portão Principal com a banda caída no chão
    desenhaPortaoPrincipalCampo(0.0f, yS, meiaAberturaPortao);
    
    // Pilares de Cimento
    desenhaPilarDeCantoCampo(xE, yI);
    desenhaPilarDeCantoCampo(xD, yI);
    desenhaPilarDeCantoCampo(xD, yS);
    desenhaPilarDeCantoCampo(xE, yS);
}

#endif // CAMPO_MUROS_H