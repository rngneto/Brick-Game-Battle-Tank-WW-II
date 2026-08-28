#ifndef DOCUMENTOS_INDIVIDUAIS_H
#define DOCUMENTOS_INDIVIDUAIS_H

#include "documentosAuxiliares.h"

extern GLuint idTexturaPapelMapa;

inline void desenhaDocumentoBrasil(float x, float y, float rot, float escX, float escY) {
    glPushMatrix();
        glTranslatef(x, y, 0.05f);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, idTexturaPapelMapa);

        // Folha do Fundo 2
        glColor3f(0.90f, 0.86f, 0.80f);
        glPushMatrix();
            glTranslatef(escX * 0.05f, escY * 0.18f, 0.001f);
            glRotatef(-3.0f, 0.0f, 0.0f, 1.0f);
            glBegin(GL_QUADS);
                glTexCoord2f(0.0f, 0.0f); glVertex3f(-escX * 0.95f, -escY, 0.0f);
                glTexCoord2f(1.0f, 0.0f); glVertex3f( escX * 0.95f, -escY, 0.0f);
                glTexCoord2f(1.0f, 1.0f); glVertex3f( escX * 0.95f,  escY, 0.0f);
                glTexCoord2f(0.0f, 1.0f); glVertex3f(-escX * 0.95f,  escY, 0.0f);
            glEnd();
        glPopMatrix();

        // Folha do Fundo 1
        glPushMatrix();
            glTranslatef(escX * 0.15f, escY * 0.05f, 0.002f);
            glRotatef(4.0f, 0.0f, 0.0f, 1.0f);
            glBegin(GL_QUADS);
                glTexCoord2f(0.0f, 0.0f); glVertex3f(-escX, -escY * 0.95f, 0.0f);
                glTexCoord2f(1.0f, 0.0f); glVertex3f( escX, -escY * 0.95f, 0.0f);
                glTexCoord2f(1.0f, 1.0f); glVertex3f( escX,  escY * 0.95f, 0.0f);
                glTexCoord2f(0.0f, 1.0f); glVertex3f(-escX,  escY * 0.95f, 0.0f);
            glEnd();
        glPopMatrix();

        // Capa Principal da Frente
        glColor3f(1.0f, 1.0f, 1.0f);
        glBegin(GL_QUADS);
            glNormal3f(0.0f, 0.0f, 1.0f);
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-escX, -escY, 0.003f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f( escX, -escY, 0.003f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f( escX,  escY, 0.003f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-escX,  escY, 0.003f);
        glEnd();
        glDisable(GL_TEXTURE_2D);

        // Margem Lateral Costurada
        glDisable(GL_LIGHTING);
        glColor3f(0.22f, 0.20f, 0.18f);
        glBegin(GL_QUADS);
            glVertex3f(-escX,         -escY, 0.004f);
            glVertex3f(-escX * 0.75f, -escY, 0.004f);
            glVertex3f(-escX * 0.75f,  escY, 0.004f);
            glVertex3f(-escX,          escY, 0.004f);
        glEnd();

        // Grampos de Costura
        glColor3f(0.65f, 0.65f, 0.70f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
            glVertex3f(-escX * 0.88f,  escY * 0.70f, 0.005f); glVertex3f(-escX * 0.88f,  escY * 0.55f, 0.005f);
            glVertex3f(-escX * 0.88f,  0.0f,         0.005f); glVertex3f(-escX * 0.88f, -escY * 0.15f, 0.005f);
            glVertex3f(-escX * 0.88f, -escY * 0.55f, 0.005f); glVertex3f(-escX * 0.88f, -escY * 0.70f, 0.005f);
        glEnd();
        glLineWidth(1.0f);

        // Carimbo Nítido "TOP SECRET"
        desenhaCarimboMilitarNitido(-escX * 0.10f, escY * 0.68f, -10.0f, 0.005f, 0.95f);

        // Tanque do Brasil
        glPushMatrix();
            glTranslatef(escX * 0.12f, -escY * 0.08f, 0.006f);
            desenhaTanqueBrasilDocumento(1.75f);
        glPopMatrix();

        // Mancha de Sangue
        glDisable(GL_TEXTURE_2D);
        glDisable(GL_LIGHTING);
        glColor3f(0.40f, 0.12f, 0.02f);
        glPushMatrix();
            glTranslatef(escX * 0.40f, -escY * 0.40f, 0.03f);
            glRotatef(-35.0f, 0.0f, 0.0f, 1.0f);

            float rx = 1.43f, ry = 0.91f;
            glBegin(GL_TRIANGLE_FAN);
                glVertex3f(0.0f, 0.0f, 0.0f);
                for (int i = 0; i <= 36; ++i) {
                    float ang = i * (2.0f * M_PI / 36.0f);
                    glVertex3f(rx * std::cos(ang), ry * std::sin(ang), 0.0f);
                }
            glEnd();

            auto desenhaGota = [](float cx, float cy, float raio) {
                glBegin(GL_TRIANGLE_FAN);
                    glVertex3f(cx, cy, 0.0f);
                    for (int i = 0; i <= 20; ++i) {
                        float ang = i * (2.0f * M_PI / 20.0f);
                        glVertex3f(cx + raio * std::cos(ang), cy + raio * std::sin(ang), 0.0f);
                    }
                glEnd();
            };

            desenhaGota(-1.30f,  0.325f, 0.26f);
            desenhaGota(-1.69f,  0.520f, 0.169f);
            desenhaGota( 1.17f, -0.260f, 0.234f);
            desenhaGota( 1.56f, -0.455f, 0.156f);
            desenhaGota(-0.39f, -0.780f, 0.208f);

            desenhaGota( 0.40f,  0.95f, 0.14f);
            desenhaGota(-0.85f,  1.05f, 0.11f);
            desenhaGota( 1.95f,  0.10f, 0.13f);
            desenhaGota(-2.10f, -0.15f, 0.10f);
            desenhaGota( 0.30f, -1.20f, 0.12f);            
        glPopMatrix();

    glPopMatrix();
}

inline void desenhaDocumentoJapao(float x, float y, float rot, float escX, float escY) {
    glPushMatrix();
        glTranslatef(x, y, 0.05f);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, idTexturaPapelMapa);
        glColor3f(1.0f, 1.0f, 1.0f);
        
        glBegin(GL_POLYGON);
            glNormal3f(0.0f, 0.0f, 1.0f);
            glTexCoord2f(0.00f, 0.00f); glVertex3f(-escX,        -escY,        0.0f);
            glTexCoord2f(1.00f, 0.00f); glVertex3f( escX,        -escY,        0.0f);
            glTexCoord2f(1.00f, 0.80f); glVertex3f( escX,         escY * 0.60f, 0.0f);
            glTexCoord2f(0.80f, 1.00f); glVertex3f( escX * 0.60f, escY,        0.0f);
            glTexCoord2f(0.00f, 1.00f); glVertex3f(-escX,         escY,        0.0f);
        glEnd();
        glDisable(GL_TEXTURE_2D);

        // Dobra 3D no Canto
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.0f, 0.0f, 0.35f);
        glBegin(GL_TRIANGLES);
            glVertex3f(escX * 0.60f, escY,        0.001f);
            glVertex3f(escX,         escY * 0.60f, 0.001f);
            glVertex3f(escX * 0.55f, escY * 0.55f, 0.001f);
        glEnd();
        glDisable(GL_BLEND);

        // Verso do papel dobrado
        glColor3f(0.82f, 0.74f, 0.58f);
        glBegin(GL_TRIANGLES);
            glVertex3f(escX * 0.60f, escY,        0.002f);
            glVertex3f(escX,         escY * 0.60f, 0.002f);
            glVertex3f(escX * 0.72f, escY * 0.72f, 0.22f);
        glEnd();

        // Fotografia Tática
        glPushMatrix();
            glTranslatef(-escX * 0.45f, escY * 0.48f, 0.003f);
            glRotatef(6.0f, 0.0f, 0.0f, 1.0f);

            glColor3f(0.92f, 0.92f, 0.90f);
            glBegin(GL_QUADS);
                glVertex3f(-1.3f, -1.6f, 0.0f);
                glVertex3f( 1.3f, -1.6f, 0.0f);
                glVertex3f( 1.3f,  1.6f, 0.0f);
                glVertex3f(-1.3f,  1.6f, 0.0f);
            glEnd();

            glColor3f(0.20f, 0.22f, 0.22f);
            glBegin(GL_QUADS);
                glVertex3f(-1.1f, -1.1f, 0.001f);
                glVertex3f( 1.1f, -1.1f, 0.001f);
                glVertex3f( 1.1f,  1.3f, 0.001f);
                glVertex3f(-1.1f,  1.3f, 0.001f);
            glEnd();

            glColor3f(0.85f, 0.15f, 0.15f);
            glLineWidth(2.5f);
            glBegin(GL_LINE_STRIP);
                glVertex3f(-0.3f, 1.2f, 0.002f);
                glVertex3f(-0.3f, 1.8f, 0.002f);
                glVertex3f( 0.3f, 1.8f, 0.002f);
                glVertex3f( 0.3f, 1.0f, 0.002f);
            glEnd();
            glLineWidth(1.0f);
        glPopMatrix();

        desenhaLinhasTextoPautado(escX, escY, 0.002f);

        glPushMatrix();
            glTranslatef(0.2f, escY * 0.15f, 0.002f);
            desenhaBandeiraJapao();
        glPopMatrix();

        glEnable(GL_LIGHTING);
    glPopMatrix();
}

inline void desenhaDocumentoItalia(float x, float y, float rot, float escX, float escY) {
    glPushMatrix();
        glTranslatef(x, y, 0.05f);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, idTexturaPapelMapa);
        glColor3f(1.0f, 1.0f, 1.0f);
        glBegin(GL_QUADS);
            glNormal3f(0.0f, 0.0f, 1.0f);
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-escX, -escY, 0.0f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f( escX, -escY, 0.0f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f( escX,  escY, 0.0f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-escX,  escY, 0.0f);
        glEnd();
        glDisable(GL_TEXTURE_2D);

        desenhaCarimboMilitarNitido(escX * 0.25f, -escY * 0.60f, 15.0f, 0.002f, 0.85f);
        desenhaLinhasTextoPautado(escX, escY, 0.002f);

        glPushMatrix();
            glTranslatef(0.0f, escY * 0.2f, 0.002f);
            desenhaBandeiraItalia();
        glPopMatrix();
    glPopMatrix();
}

inline void desenhaDocumentoAlemanha(float x, float y, float rot, float escX, float escY) {
    glPushMatrix();
        glTranslatef(x, y, 0.05f);
        glRotatef(rot, 0.0f, 0.0f, 1.0f);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, idTexturaPapelMapa);

        // Folha de Trás
        glColor3f(0.88f, 0.85f, 0.78f);
        glPushMatrix();
            glTranslatef(escX * 0.12f, -escY * 0.08f, 0.001f);
            glRotatef(-5.0f, 0.0f, 0.0f, 1.0f);
            glBegin(GL_QUADS);
                glTexCoord2f(0.0f, 0.0f); glVertex3f(-escX, -escY, 0.0f);
                glTexCoord2f(1.0f, 0.0f); glVertex3f( escX, -escY, 0.0f);
                glTexCoord2f(1.0f, 1.0f); glVertex3f( escX,  escY, 0.0f);
                glTexCoord2f(0.0f, 1.0f); glVertex3f(-escX,  escY, 0.0f);
            glEnd();
        glPopMatrix();

        // Folha Principal
        glColor3f(1.0f, 1.0f, 1.0f);
        glBegin(GL_QUADS);
            glNormal3f(0.0f, 0.0f, 1.0f);
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-escX, -escY, 0.002f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f( escX, -escY, 0.002f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f( escX,  escY, 0.002f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-escX,  escY, 0.002f);
        glEnd();
        glDisable(GL_TEXTURE_2D);

        desenhaCarimboMilitarNitido(-escX * 0.20f, escY * 0.65f, 10.0f, 0.003f, 0.95f);
        desenhaLinhasTextoPautado(escX, escY, 0.003f);

        glPushMatrix();
            glTranslatef(0.0f, escY * 0.2f, 0.003f);
            desenhaInsigniaAlemanhaDocumento();
        glPopMatrix();

    glPopMatrix();
}

#endif // DOCUMENTOS_INDIVIDUAIS_H