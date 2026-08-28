#ifndef CAMPO_TERRENO_INTERNO_H
#define CAMPO_TERRENO_INTERNO_H

#include "dependencias.h"
#include "todasTexturas.h" 

// Desenha a malha asfáltica/paralelepípedo do acampamento/bunker
inline void desenhaRuasBunker() {
    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);
    
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, id_texturas[3]);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    glColor3f(0.12f, 0.12f, 0.12f);
    
    float zRua = 0.02f; 
    float escalaPedra = 5.0f; 

    glBegin(GL_QUADS);
        // ==========================================
        // 1. RUA HORIZONTAL (Cruza os prédios)
        // Largura X: 176 unidades (-88 a 88)
        // Altura Y: 14 unidades (-6 a 8)
        // ==========================================
        float repHorizX = 176.0f / escalaPedra;
        float repHorizY = 14.0f / escalaPedra;

        glTexCoord2f(0.0f, 0.0f);           glVertex3f(-88.0f, -6.0f, zRua);
        glTexCoord2f(repHorizX, 0.0f);      glVertex3f( 88.0f, -6.0f, zRua);
        glTexCoord2f(repHorizX, repHorizY); glVertex3f( 88.0f,  8.0f, zRua);
        glTexCoord2f(0.0f, repHorizY);      glVertex3f(-88.0f,  8.0f, zRua);

        // ==========================================
        // 2. RUA VERTICAL ESQUERDA
        // Largura X: 10 unidades (-36 a -26)
        // Altura Y: 94 unidades (-46 a 48)
        // ==========================================
        float repVertX = 10.0f / escalaPedra;
        float repVertY = 94.0f / escalaPedra;

        glTexCoord2f(0.0f, 0.0f);         glVertex3f(-36.0f, -46.0f, zRua);
        glTexCoord2f(repVertX, 0.0f);     glVertex3f(-26.0f, -46.0f, zRua);
        glTexCoord2f(repVertX, repVertY); glVertex3f(-26.0f,  48.0f, zRua);
        glTexCoord2f(0.0f, repVertY);     glVertex3f(-36.0f,  48.0f, zRua);

        // ==========================================
        // 3. RUA VERTICAL DIREITA
        // Largura X: 10 unidades (26 a 36)
        // Altura Y: 94 unidades (-46 a 48)
        // ==========================================
        glTexCoord2f(0.0f, 0.0f);         glVertex3f( 26.0f, -46.0f, zRua);
        glTexCoord2f(repVertX, 0.0f);     glVertex3f( 36.0f, -46.0f, zRua);
        glTexCoord2f(repVertX, repVertY); glVertex3f( 36.0f,  48.0f, zRua);
        glTexCoord2f(0.0f, repVertY);     glVertex3f( 26.0f,  48.0f, zRua);
        
        // ==========================================
        // 4. RUA DO PORTÃO (Fundo do Casarão)
        // Conecta as duas ruas verticais e vai até o portão principal
        // Largura X: 72 unidades (-36 a 36)
        // Altura Y: 10 unidades (48 a 58)
        // ==========================================
        float repPortaoX = 72.0f / escalaPedra;
        float repPortaoY = 10.0f / escalaPedra;

        glTexCoord2f(0.0f, 0.0f);             glVertex3f(-36.0f, 48.0f, zRua);
        glTexCoord2f(repPortaoX, 0.0f);       glVertex3f( 36.0f, 48.0f, zRua);
        glTexCoord2f(repPortaoX, repPortaoY); glVertex3f( 36.0f, 58.0f, zRua);
        glTexCoord2f(0.0f, repPortaoY);       glVertex3f(-36.0f, 58.0f, zRua);
    glEnd();

    glPopAttrib();
}

#endif // CAMPO_TERRENO_INTERNO_H