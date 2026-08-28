#ifndef DOCUMENTOS_BANDEIRAS_H
#define DOCUMENTOS_BANDEIRAS_H

#include <cmath>
#include "dependencias.h"
#include "documentosConstantes.h"

extern void desenhaSimboloInsigniaAlemanha(float tamanho);

inline void desenhaBandeiraBrasilNormal() {
    glDisable(GL_LIGHTING);
    float w = BANDEIRA_LARGURA_PADRAO, h = BANDEIRA_ALTURA_PADRAO;

    // Retângulo Verde
    glColor3f(0.0f, 0.58f, 0.23f);
    glBegin(GL_QUADS);
        glVertex3f(-w, -h, Z_CAMADA_BASE);
        glVertex3f( w, -h, Z_CAMADA_BASE);
        glVertex3f( w,  h, Z_CAMADA_BASE);
        glVertex3f(-w,  h, Z_CAMADA_BASE);
    glEnd();

    // Losango Amarelo
    float marginX = 0.4f, marginY = 0.3f;
    glColor3f(0.97f, 0.82f, 0.0f);
    glBegin(GL_QUADS);
        glVertex3f( 0.0f,        h - marginY, Z_CAMADA_MEDIA);
        glVertex3f(-w + marginX, 0.0f,        Z_CAMADA_MEDIA);
        glVertex3f( 0.0f,       -h + marginY, Z_CAMADA_MEDIA);
        glVertex3f( w - marginX, 0.0f,        Z_CAMADA_MEDIA);
    glEnd();

    // Círculo Azul Central
    float raioAzul = 0.85f;
    glColor3f(0.08f, 0.15f, 0.50f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, 0.0f, Z_CAMADA_TOPO);
        for (int i = 0; i <= 50; ++i) {
            float ang = i * (2.0f * M_PI / 50.0f);
            glVertex3f(raioAzul * std::cos(ang), raioAzul * std::sin(ang), Z_CAMADA_TOPO);
        }
    glEnd();
}

inline void desenhaBandeiraJapao() {
    glDisable(GL_LIGHTING);
    glColor3f(0.95f, 0.95f, 0.95f);
    glBegin(GL_QUADS);
        glVertex3f(-BANDEIRA_LARGURA_PADRAO, -BANDEIRA_ALTURA_PADRAO, Z_CAMADA_BASE);
        glVertex3f( BANDEIRA_LARGURA_PADRAO, -BANDEIRA_ALTURA_PADRAO, Z_CAMADA_BASE);
        glVertex3f( BANDEIRA_LARGURA_PADRAO,  BANDEIRA_ALTURA_PADRAO, Z_CAMADA_BASE);
        glVertex3f(-BANDEIRA_LARGURA_PADRAO,  BANDEIRA_ALTURA_PADRAO, Z_CAMADA_BASE);
    glEnd();

    glColor3f(0.80f, 0.05f, 0.05f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, 0.0f, Z_CAMADA_MEDIA);
        for (int i = 0; i <= 40; ++i) {
            float ang = i * (2.0f * M_PI / 40.0f);
            glVertex3f(0.95f * std::cos(ang), 0.95f * std::sin(ang), Z_CAMADA_MEDIA);
        }
    glEnd();
}

inline void desenhaBandeiraItalia() {
    glDisable(GL_LIGHTING);
    float w = 0.93f, h = BANDEIRA_ALTURA_PADRAO;

    glColor3f(0.0f, 0.55f, 0.22f);
    glBegin(GL_QUADS);
        glVertex3f(-3.0f * w, -h, Z_CAMADA_BASE);
        glVertex3f(-1.0f * w, -h, Z_CAMADA_BASE);
        glVertex3f(-1.0f * w,  h, Z_CAMADA_BASE);
        glVertex3f(-3.0f * w,  h, Z_CAMADA_BASE);
    glEnd();

    glColor3f(0.95f, 0.95f, 0.95f);
    glBegin(GL_QUADS);
        glVertex3f(-1.0f * w, -h, Z_CAMADA_BASE);
        glVertex3f( 1.0f * w, -h, Z_CAMADA_BASE);
        glVertex3f( 1.0f * w,  h, Z_CAMADA_BASE);
        glVertex3f(-1.0f * w,  h, Z_CAMADA_BASE);
    glEnd();

    glColor3f(0.80f, 0.05f, 0.05f);
    glBegin(GL_QUADS);
        glVertex3f( 1.0f * w, -h, Z_CAMADA_BASE);
        glVertex3f( 3.0f * w, -h, Z_CAMADA_BASE);
        glVertex3f( 3.0f * w,  h, Z_CAMADA_BASE);
        glVertex3f( 1.0f * w,  h, Z_CAMADA_BASE);
    glEnd();
}

inline void desenhaInsigniaAlemanhaDocumento() {
    glDisable(GL_LIGHTING);
    glColor3f(0.80f, 0.05f, 0.05f);
    glBegin(GL_QUADS);
        glVertex3f(-BANDEIRA_LARGURA_PADRAO, -BANDEIRA_ALTURA_PADRAO, Z_CAMADA_BASE);
        glVertex3f( BANDEIRA_LARGURA_PADRAO, -BANDEIRA_ALTURA_PADRAO, Z_CAMADA_BASE);
        glVertex3f( BANDEIRA_LARGURA_PADRAO,  BANDEIRA_ALTURA_PADRAO, Z_CAMADA_BASE);
        glVertex3f(-BANDEIRA_LARGURA_PADRAO,  BANDEIRA_ALTURA_PADRAO, Z_CAMADA_BASE);
    glEnd();

    glColor3f(0.95f, 0.95f, 0.95f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, 0.0f, Z_CAMADA_MEDIA);
        for (int i = 0; i <= 40; ++i) {
            float ang = i * (2.0f * M_PI / 40.0f);
            glVertex3f(1.1f * std::cos(ang), 1.1f * std::sin(ang), Z_CAMADA_MEDIA);
        }
    glEnd();

    glPushMatrix();
        glTranslatef(0.0f, 0.0f, Z_CAMADA_TOPO);
        desenhaSimboloInsigniaAlemanha(2.2f);
    glPopMatrix();
}

#endif // DOCUMENTOS_BANDEIRAS_H