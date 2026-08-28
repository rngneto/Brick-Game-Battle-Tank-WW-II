#ifndef TANQUE_GULAG_H
#define TANQUE_GULAG_H

#include "desenhaCubo.h"
#include "dependencias.h"
#include "tanqueJogador.h"

inline void desenharTanqueInimigoBlocosPretos(float x, float y, float escala)
{
    float tamanho = 1.0f;
    float pR = 0.30f, pG = 0.10f, pB = 0.10f;

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(escala, escala, escala);

    glDisable(GL_LIGHTING);

    desenhaCubo(0.0f,  3.5f, 0.5f, tamanho, pR, pG, pB); 
    desenhaCubo(0.0f,  2.5f, 0.5f, tamanho, pR, pG, pB); 
    desenhaCubo(-1.0f, 2.5f, 0.5f, tamanho, pR, pG, pB);
    desenhaCubo( 1.0f, 2.5f, 0.5f, tamanho, pR, pG, pB);

    desenhaCubo(-3.0f, 3.5f, 0.5f, 1.0f, pR, pG, pB);
    desenhaCubo(-2.0f, 3.5f, 0.5f, 1.0f, pR, pG, pB);
    desenhaCubo( 2.0f, 3.5f, 0.5f, 1.0f, pR, pG, pB);
    desenhaCubo( 3.0f, 3.5f, 0.5f, 1.0f, pR, pG, pB);

    desenhaCubo(0.0f,  1.5f, 0.5f, tamanho, pR, pG, pB);
    desenhaCubo(-1.0f, 1.5f, 0.5f, tamanho, pR, pG, pB);
    desenhaCubo( 1.0f, 1.5f, 0.5f, tamanho, pR, pG, pB);

    desenhaCubo(-3.0f, 1.6f, 0.5f, 1.0f, pR, pG, pB);
    desenhaCubo(-2.0f, 1.5f, 0.5f, 1.0f, pR, pG, pB);
    desenhaCubo( 2.0f, 1.5f, 0.5f, 1.0f, pR, pG, pB);
    desenhaCubo( 3.0f, 1.6f, 0.5f, 1.0f, pR, pG, pB);

    desenhaCubo(0.0f, -0.6f, 0.5f, tamanho, pR, pG, pB);
    desenhaCubo(0.0f, -1.6f, 0.4f, tamanho, pR, pG, pB);

    desenhaCubo(-3.0f, -1.5f, 0.5f, 1.0f, pR, pG, pB);
    desenhaCubo(-2.0f, -0.5f, 0.6f, 1.0f, pR, pG, pB);
    desenhaCubo(-1.0f,  0.4f, 0.5f, 0.9f, pR, pG, pB);

    desenhaCubo( 1.0f,  0.4f, 0.5f, 0.9f, pR, pG, pB);
    desenhaCubo( 2.0f, -0.5f, 0.6f, 1.0f, pR, pG, pB);
    desenhaCubo( 3.0f, -1.5f, 0.5f, 1.0f, pR, pG, pB);

    glEnable(GL_LIGHTING);
    glPopMatrix();
}

inline void desenhaTanqueGulagInimigo(float x, float y)
{
    desenharTanqueInimigoBlocosPretos(x, y, 0.5f);
}

inline void desenhaBrasilGulag(float i, float j, int direcao)
{
    float tamanho = 1.0f;  

    float verdeR = 0.0f,    verdeG = 0.57f,   verdeB = 0.0f;      
    float amareloR = 0.9725f, amareloG = 0.7647f, amareloB = 0.0039f; 

    glPushMatrix();

    glTranslatef(i, j, 0.0f); 
    glRotatef(direcao, 0.0f, 0.0f, 1.0f);

    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);

    desenhaCubo(0.0f, 1.0f, 0.5f, tamanho, amareloR, amareloG, amareloB);
    desenhaCubo(0.0f, 0.0f, 0.5f, tamanho, verdeR, verdeG, verdeB);

    desenhaCubo(-tamanho, -1.0f, 0.5f, tamanho, amareloR, amareloG, amareloB);
    desenhaCubo(-tamanho,  0.0f, 0.5f, tamanho, amareloR, amareloG, amareloB);

    desenhaCubo(tamanho, -1.0f, 0.5f, tamanho, amareloR, amareloG, amareloB);
    desenhaCubo(tamanho,  0.0f, 0.5f, tamanho, amareloR, amareloG, amareloB);

    glColor3f(verdeR, verdeG, verdeB);

    glBegin(GL_QUADS);
        glVertex3f(-1.5f, -1.5f, 1.001f);
        glVertex3f(-0.5f, -1.5f, 1.001f);
        glVertex3f(-0.5f,  0.5f, 1.001f);
        glVertex3f(-1.5f,  0.5f, 1.001f);
        
        glVertex3f(0.5f, -1.5f, 1.001f);
        glVertex3f(1.5f, -1.5f, 1.001f);
        glVertex3f(1.5f,  0.5f, 1.001f);
        glVertex3f(0.5f,  0.5f, 1.001f);
    glEnd();

    glPushMatrix();
        glTranslatef(0.0f, -0.5f, 1.01f);
        
        glColor3f(amareloR, amareloG, amareloB);
        glBegin(GL_TRIANGLES);
            glVertex3f(0.0f, 0.8f, 0.0f);
            glVertex3f(-0.6f, 0.0f, 0.0f);
            glVertex3f(0.6f, 0.0f, 0.0f);

            glVertex3f(0.0f, -0.8f, 0.0f);
            glVertex3f(-0.6f, 0.0f, 0.0f);
            glVertex3f(0.6f, 0.0f, 0.0f);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.6f);
        glBegin(GL_TRIANGLE_FAN);
            glVertex3f(0.0f, 0.0f, 0.001f);
            int segmentos = 12;
            for (int s = 0; s <= segmentos; s++) {
                float ang = (float)s / segmentos * 2.0f * 3.14159265f;
                glVertex3f(cosf(ang) * 0.3f, sinf(ang) * 0.3f, 0.001f);
            }
        glEnd();
    glPopMatrix();

    glPopAttrib();
    glPopMatrix();
    
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

inline void desenhaTanqueGulagJogador(float x, float y)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(0.5f, 0.5f, 0.5f);
    
    glColor3f(1.0f, 1.0f, 1.0f);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    
    desenhaBrasilGulag(0.0f, 0.0f, 0);
    
    glPopMatrix();
}

#endif // TANQUE_GULAG_H