#ifndef DESENHA_LAMA_H
#define DESENHA_LAMA_H

#include "dependencias.h"
#include "todasTexturas.h"
#include "ambienteConstantes.h" // Inclui os limites do bunker (LIMIT_IN_X e LIMIT_IN_Y)

// Função para desenhar o terreno de lama completo da Fase 2 com textura (ID 8)
inline void desenhaLama()
{
    // Salva os estados globais para isolar a textura e a iluminação
    glPushAttrib(GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_ENABLE_BIT);
    glPushMatrix();
    
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);

    // Ativa a textura de lama (ID 8)
    glBindTexture(GL_TEXTURE_2D, id_texturas[8]);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    // Configurações para suavizar e repetir a textura perfeitamente
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // Cor da lama
    glColor3f(0.17f, 0.13f, 0.11f);

    // Escala de repetição da textura proporcional à área interna
    float repeticaoX = (LIMIT_IN_X * 2.0f) / 5.0f;
    float repeticaoY = (LIMIT_IN_Y * 2.0f) / 5.0f;

    // A lama ocupa exatamente toda a área interna delimitada pelos muros do bunker
    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f);             glVertex3f(-LIMIT_IN_X, -LIMIT_IN_Y, 0.0f);
        glTexCoord2f(repeticaoX, 0.0f);       glVertex3f( LIMIT_IN_X, -LIMIT_IN_Y, 0.0f);
        glTexCoord2f(repeticaoX, repeticaoY); glVertex3f( LIMIT_IN_X,  LIMIT_IN_Y, 0.0f);
        glTexCoord2f(0.0f, repeticaoY);       glVertex3f(-LIMIT_IN_X,  LIMIT_IN_Y, 0.0f);
    glEnd();

    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
    glPopAttrib(); 
}

#endif // DESENHA_LAMA_H