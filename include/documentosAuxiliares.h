#ifndef DOCUMENTOS_AUXILIARES_H
#define DOCUMENTOS_AUXILIARES_H

#include "documentosBandeiras.h"

inline void desenhaTanqueBrasilDocumento(float esc) {
    glDisable(GL_LIGHTING);
    
    // Canhão Amarelo (Bloco Superior)
    glColor3f(0.97f, 0.82f, 0.0f);
    glBegin(GL_QUADS);
        glVertex3f(-0.6f * esc,  0.8f * esc, 0.001f);
        glVertex3f( 0.6f * esc,  0.8f * esc, 0.001f);
        glVertex3f( 0.6f * esc,  2.0f * esc, 0.001f);
        glVertex3f(-0.6f * esc,  2.0f * esc, 0.001f);
    glEnd();

    // Corpo com a Bandeira do Brasil estampada
    glPushMatrix();
        glScalef(0.7f * esc, 0.7f * esc, 1.0f);
        desenhaBandeiraBrasilNormal();
    glPopMatrix();

    glEnable(GL_LIGHTING);
}

inline void desenhaCarimboMilitarNitido(float cx, float cy, float rotDeg, float zOffset, float esc = 1.0f) {
    glPushMatrix();
        glTranslatef(cx, cy, zOffset);
        glRotatef(rotDeg, 0.0f, 0.0f, 1.0f);
        glDisable(GL_LIGHTING);

        // Moldura Externa Retangular Vermelha
        glColor3f(0.82f, 0.10f, 0.10f);
        glLineWidth(3.0f);
        float w = 2.0f * esc, h = 0.55f * esc;
        
        glBegin(GL_LINE_LOOP);
            glVertex3f(-w, -h, 0.0f);
            glVertex3f( w, -h, 0.0f);
            glVertex3f( w,  h, 0.0f);
            glVertex3f(-w,  h, 0.0f);
        glEnd();

        // Moldura Interna Fina
        glLineWidth(1.2f);
        float iw = w - 0.12f * esc, ih = h - 0.10f * esc;
        glBegin(GL_LINE_LOOP);
            glVertex3f(-iw, -ih, 0.0f);
            glVertex3f( iw, -ih, 0.0f);
            glVertex3f( iw,  ih, 0.0f);
            glVertex3f(-iw,  ih, 0.0f);
        glEnd();

        // Texto Simulado ("TOP SECRET")
        glLineWidth(2.2f);
        float tw = iw - 0.25f * esc;
        glBegin(GL_LINES);
            glVertex3f(-tw,  0.12f * esc, 0.0f); glVertex3f(tw,  0.12f * esc, 0.0f);
            glVertex3f(-tw, -0.12f * esc, 0.0f); glVertex3f(tw, -0.12f * esc, 0.0f);
        glEnd();

        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);
    glPopMatrix();
}

inline void desenhaLinhasTextoPautado(float escX, float escY, float zOffset) {
    glDisable(GL_LIGHTING);
    glColor3f(0.50f, 0.48f, 0.42f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
        for (int i = 0; i < 4; ++i) {
            float yPos = -escY * 0.25f - (i * escY * 0.14f);
            glVertex3f(-escX * 0.65f, yPos, zOffset);
            glVertex3f( escX * 0.65f, yPos, zOffset);
        }
    glEnd();
    glLineWidth(1.0f);
}

#endif // DOCUMENTOS_AUXILIARES_H