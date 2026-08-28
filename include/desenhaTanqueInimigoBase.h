#ifndef DESENHA_TANQUE_INIMIGO_BASE_H
#define DESENHA_TANQUE_INIMIGO_BASE_H

#include "todasTexturas.h"
#include "faseJogo.h" 

struct CorRGB
{
    float r;
    float g;
    float b;
};

// Cubo Universal: Mapeia as coordenadas UV nas 6 faces
inline void desenhaCuboUniversal(float cx, float cy, float cz, float tamanho, float r, float g, float b)
{
    float d = tamanho / 2.0f;
    glColor3f(r, g, b);
    
    glBegin(GL_QUADS);
    // Face Z superior (Topo)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - d, cy - d, cz + d);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(cx + d, cy - d, cz + d);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx + d, cy + d, cz + d);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(cx - d, cy + d, cz + d);
    
    // Face Z inferior (Fundo)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - d, cy - d, cz - d);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(cx - d, cy + d, cz - d);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx + d, cy + d, cz - d);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(cx + d, cy - d, cz - d);
    
    // Face Y superior (Frente)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - d, cy + d, cz - d);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(cx - d, cy + d, cz + d);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx + d, cy + d, cz + d);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(cx + d, cy + d, cz - d);
    
    // Face Y inferior (Trás)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - d, cy - d, cz - d);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(cx + d, cy - d, cz - d);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx + d, cy - d, cz + d);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(cx - d, cy - d, cz + d);
    
    // Face X direita
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx + d, cy - d, cz - d);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(cx + d, cy + d, cz - d);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx + d, cy + d, cz + d);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(cx + d, cy - d, cz + d);
    
    // Face X esquerda
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - d, cy - d, cz - d);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(cx - d, cy - d, cz + d);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx - d, cy + d, cz + d);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(cx - d, cy + d, cz - d);
    glEnd();
}

inline void desenhaTanqueInimigoBase(
    float x, float y, float direcao,
    const CorRGB& corCorpo, const CorRGB& corCanhao,
    const CorRGB& corEsteiraEsquerda, const CorRGB& corEsteiraDireita)
{
    constexpr float tamanho = 1.0f;

    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);
    glDisable(GL_LIGHTING);

    if (faseAtual == 2) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, id_texturas[35]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    } else {
        glDisable(GL_TEXTURE_2D);
    }

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(direcao, 0.0f, 0.0f, 1.0f);

    desenhaCuboUniversal(0.0f, 0.0f, 0.5f, tamanho, corCorpo.r, corCorpo.g, corCorpo.b); 
    desenhaCuboUniversal(0.0f, tamanho, 0.5f, tamanho, corCanhao.r, corCanhao.g, corCanhao.b); 
    desenhaCuboUniversal(-tamanho, -tamanho, 0.5f, tamanho, corEsteiraEsquerda.r, corEsteiraEsquerda.g, corEsteiraEsquerda.b); 
    desenhaCuboUniversal(-tamanho, 0.0f, 0.5f, tamanho, corEsteiraEsquerda.r, corEsteiraEsquerda.g, corEsteiraEsquerda.b); 
    desenhaCuboUniversal(tamanho, -tamanho, 0.5f, tamanho, corEsteiraDireita.r, corEsteiraDireita.g, corEsteiraDireita.b); 
    desenhaCuboUniversal(tamanho, 0.0f, 0.5f, tamanho, corEsteiraDireita.r, corEsteiraDireita.g, corEsteiraDireita.b);

    glPopMatrix();
    glPopAttrib(); 
}

#endif // DESENHA_TANQUE_INIMIGO_BASE_H