#ifndef AVIAO_COLISAO_H
#define AVIAO_COLISAO_H

#include "dependencias.h"
#include "aviaoVariaveisGlobais.h"

inline void desenhaWireframeAviaoAlemao() {
    glDisable(GL_LIGHTING);
    glColor3f(0.0f, 1.0f, 0.0f);

    float t = 1.05f;
    float posWfX = alemaoCaiuNoChao ? alemaoCaidoX : aviaoX;
    float posWfY = alemaoCaiuNoChao ? alemaoCaidoY : aviaoY;

    glPushMatrix();
        glTranslatef(posWfX, posWfY, 0.0f);
        glRotatef(anguloVoo, 0.0f, 0.0f, 1.0f);

        glPushMatrix(); glTranslatef(0.0f,  2.0f, 0.5f); glutWireCube(t); glPopMatrix();
        glPushMatrix(); glTranslatef(0.0f,  1.0f, 0.5f); glutWireCube(t); glPopMatrix();
        glPushMatrix(); glTranslatef(0.0f,  0.0f, 0.5f); glutWireCube(t); glPopMatrix();
        glPushMatrix(); glTranslatef(0.0f, -1.0f, 0.5f); glutWireCube(t); glPopMatrix();
        glPushMatrix(); glTranslatef(0.0f, -2.0f, 0.5f); glutWireCube(t); glPopMatrix();

        glPushMatrix(); glTranslatef(-1.0f, 0.0f, 0.5f); glutWireCube(t); glPopMatrix();
        glPushMatrix(); glTranslatef(-2.0f, 0.0f, 0.5f); glutWireCube(t); glPopMatrix();
        
        glPushMatrix(); 
            glTranslatef(-0.15f, 0.05f, 0.0f); 
            glRotatef(8.0f, 0.0f, 0.0f, 1.0f); 
            glTranslatef(-3.0f, 0.0f, 0.5f);   
            glutWireCube(t); 
        glPopMatrix();

        glPushMatrix(); glTranslatef( 1.0f, 0.0f, 0.5f); glutWireCube(t); glPopMatrix();
        glPushMatrix(); glTranslatef( 2.0f, 0.0f, 0.5f); glutWireCube(t); glPopMatrix();
        
        glPushMatrix(); 
            glTranslatef(0.15f, -0.05f, 0.0f);  
            glRotatef(-10.0f, 0.0f, 0.0f, 1.0f); 
            glTranslatef(3.0f, 0.0f, 0.5f);     
            glutWireCube(t); 
        glPopMatrix();

        glPushMatrix(); glTranslatef(0.0f, -2.0f, 1.5f); glutWireCube(t); glPopMatrix();
        glPushMatrix(); glTranslatef(-1.0f, -2.0f, 0.5f); glutWireCube(t); glPopMatrix();
        glPushMatrix(); glTranslatef( 1.0f, -2.0f, 0.5f); glutWireCube(t); glPopMatrix();

    glPopMatrix();
    glEnable(GL_LIGHTING);
}

inline bool verificaColisaoAviaoCaido(float px, float py, float raio = 0.8f) {
    if (!alemaoCaiuNoChao) return false;

    for (const auto& p : gradeColisaoAviao) {
        float dx = px - p.x;
        float dy = py - p.y;
        if ((dx * dx + dy * dy) < (raio + 0.5f) * (raio + 0.5f)) {
            return true;
        }
    }
    return false;
}

#endif // AVIAO_COLISAO_H