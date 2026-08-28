#ifndef DESENHA_CASARAO_JANELAS_H
#define DESENHA_CASARAO_JANELAS_H

#include <cmath>
#include "dependencias.h"
#include "prediosComuns.h"
#include "tanqueJogador.h"

// Declaração externa para o compilador achar a textura do jumpscare
extern GLuint idTexturaJumpScare;

inline void desenhaJanelaFrente(float x, float largJanela, float y, float zBase, float alturaJanela)
{
    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(x, y, zBase);
    glTexCoord2f(1.0f, 0.0f);
    glVertex3f(x + largJanela, y, zBase);
    glTexCoord2f(1.0f, 1.0f);
    glVertex3f(x + largJanela, y, zBase + alturaJanela);
    glTexCoord2f(0.0f, 1.0f);
    glVertex3f(x, y, zBase + alturaJanela);
}

inline void desenhaJanelaLateral(float xFace, float y, float largJanela, float zBase, float alturaJanela)
{
    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(xFace, y, zBase);
    glTexCoord2f(1.0f, 0.0f);
    glVertex3f(xFace, y - largJanela, zBase);
    glTexCoord2f(1.0f, 1.0f);
    glVertex3f(xFace, y - largJanela, zBase + alturaJanela);
    glTexCoord2f(0.0f, 1.0f);
    glVertex3f(xFace, y, zBase + alturaJanela);
}

inline void desenhaJanelasCasarao(float x, float y, float l, float p, float h, float wWing, float pWing, float hWing, float corMoldura[3], float corPeitoril[3], float corTravessa[3])
{
    int numJanelas = (l > 9.0f) ? 5 : (l > 7.0f ? 4 : 3);
    float larguraJanela = l * 0.10f;
    float espaco = l / (float)(numJanelas + 1);
    int janelaCentro = (numJanelas + 1) / 2;
    float zBaseJanela = h * 0.22f;
    float alturaJanela = h * 0.38f;

    int contadorJanelas = 0; // Nosso controlador para isolar um único cômodo

    auto desenhaJanela3D = [&](float x0, float y0, float x1, float y1, float zBase, float alturaJ, float nx, float ny)
    {
        contadorJanelas++;

        // Apenas a janela 4 (canto direito) estará com a luz acesa e com alguém olhando
        bool isLit = (faseAtual == 2 && contadorJanelas == 4);

        float dx = x1 - x0, dy = y1 - y0;
        float comp = sqrtf(dx * dx + dy * dy);
        float ex = (comp > 0.0001f) ? dx / comp : 0.0f;
        float ey = (comp > 0.0001f) ? dy / comp : 0.0f;
        float m = 0.04f;

        float fx0 = x0 - ex * m, fy0 = y0 - ey * m;
        float fx1 = x1 + ex * m, fy1 = y1 + ey * m;

        glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT);

        // 1. BATENTE / PEITORIL DE CIMENTO
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, id_texturas[6]);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glColor3f(corPeitoril[0], corPeitoril[1], corPeitoril[2]);

        float offPeitoril = 0.06f, altPeitoril = 0.05f, folgaPeitoril = 0.05f;
        float sx0 = fx0 - ex * folgaPeitoril, sy0 = fy0 - ey * folgaPeitoril;
        float sx1 = fx1 + ex * folgaPeitoril, sy1 = fy1 + ey * folgaPeitoril;
        float zTopoPeitoril = zBase, zBasePeitoril = zBase - altPeitoril;

        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zBasePeitoril);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zBasePeitoril);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zTopoPeitoril);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zTopoPeitoril);

        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(sx0, sy0, zTopoPeitoril);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(sx1, sy1, zTopoPeitoril);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zTopoPeitoril);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zTopoPeitoril);

        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(sx1, sy1, zBasePeitoril);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(sx0, sy0, zBasePeitoril);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zBasePeitoril);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zBasePeitoril);

        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(sx0, sy0, zBasePeitoril);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zBasePeitoril);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(sx0 + nx * offPeitoril, sy0 + ny * offPeitoril, zTopoPeitoril);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(sx0, sy0, zTopoPeitoril);

        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zBasePeitoril);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(sx1, sy1, zBasePeitoril);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(sx1, sy1, zTopoPeitoril);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(sx1 + nx * offPeitoril, sy1 + ny * offPeitoril, zTopoPeitoril);
        glEnd();

        // 2. FORRA / MOLDURA EXTERNA (Madeira Texturizada)
        glBindTexture(GL_TEXTURE_2D, id_texturas[5]);
        glColor3f(corMoldura[0], corMoldura[1], corMoldura[2]);
        float offFrame = 0.020f;
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(fx0 + nx * offFrame, fy0 + ny * offFrame, zBase);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(fx1 + nx * offFrame, fy1 + ny * offFrame, zBase);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(fx1 + nx * offFrame, fy1 + ny * offFrame, zBase + alturaJ + m * 2.0f);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(fx0 + nx * offFrame, fy0 + ny * offFrame, zBase + alturaJ + m * 2.0f);
        glEnd();

        // 3. VIDRO RECUADO
        glBindTexture(GL_TEXTURE_2D, id_texturas[29]);

        if (isLit)
        {
            // LUZ ACESA: Amarelo quente vindo de dentro do cômodo
            glColor3f(0.95f, 0.75f, 0.35f);
            GLfloat emissaoLuz[] = {0.45f, 0.35f, 0.10f, 1.0f};
            glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emissaoLuz);
        }
        else
        {
            // APAGADA: Reflete o breu da noite
            if (faseAtual == 2)
                glColor3f(0.12f, 0.12f, 0.15f);
            else
                glColor3f(1.0f, 1.0f, 1.0f);

            GLfloat semEmissao[] = {0.0f, 0.0f, 0.0f, 1.0f};
            glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, semEmissao);
        }

        float offGlass = 0.022f;
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(x0 + nx * offGlass, y0 + ny * offGlass, zBase + m);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(x1 + nx * offGlass, y1 + ny * offGlass, zBase + m);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(x1 + nx * offGlass, y1 + ny * offGlass, zBase + alturaJ + m);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(x0 + nx * offGlass, y0 + ny * offGlass, zBase + alturaJ + m);
        glEnd();

        glPopAttrib(); // Limpa as emissões de luz para não vazar pro resto
        
        // 4. CRUZETA / TRAVESSAS GROSSAS (Madeira Texturizada)
        glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, id_texturas[5]);
        glColor3f(corTravessa[0], corTravessa[1], corTravessa[2]);

        float espT = 0.035f;
        float offTrav = 0.028f; // Afastado para 0.028 (A pessoa fica presa entre o vidro e isso)
        float midX = (x0 + x1) * 0.5f, midY = (y0 + y1) * 0.5f;
        float midZ = zBase + m + alturaJ * 0.5f;

        glBegin(GL_QUADS);
        // Travessa vertical
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(midX - ex * espT + nx * offTrav, midY - ey * espT + ny * offTrav, zBase + m);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(midX + ex * espT + nx * offTrav, midY + ey * espT + ny * offTrav, zBase + m);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(midX + ex * espT + nx * offTrav, midY + ey * espT + ny * offTrav, zBase + alturaJ + m);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(midX - ex * espT + nx * offTrav, midY - ey * espT + ny * offTrav, zBase + alturaJ + m);

        // Travessa horizontal
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(x0 + nx * offTrav, y0 + ny * offTrav, midZ - espT);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(x1 + nx * offTrav, y1 + ny * offTrav, midZ - espT);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(x1 + nx * offTrav, y1 + ny * offTrav, midZ + espT);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(x0 + nx * offTrav, y0 + ny * offTrav, midZ + espT);
        glEnd();

        glPopAttrib();
    };

    // 1. Frente principal
    for (int i = 1; i <= numJanelas; ++i)
    {
        if (i == janelaCentro)
            continue;
        float jx = x + espaco * i - larguraJanela * 0.5f;
        desenhaJanela3D(jx, y, jx + larguraJanela, y, zBaseJanela, alturaJanela, 0.0f, 1.0f);
    }

    // 2. Janelas traseiras extremas das asas (As pontas do "U")
    float yFundoAsas = y - p + 0.1f - pWing;
    float centroAsaEsqX = x + wWing * 0.5f;
    float centroAsaDirX = x + l - wWing * 0.5f;

    desenhaJanela3D(centroAsaEsqX - larguraJanela * 0.5f, yFundoAsas, centroAsaEsqX + larguraJanela * 0.5f, yFundoAsas, zBaseJanela, alturaJanela, 0.0f, -1.0f);
    desenhaJanela3D(centroAsaDirX - larguraJanela * 0.5f, yFundoAsas, centroAsaDirX + larguraJanela * 0.5f, yFundoAsas, zBaseJanela, alturaJanela, 0.0f, -1.0f);

    // 3. Laterais do Casarão e Asas
    float espacoLatMain = p / 3.0f;
    float espacoLatWing = pWing / 3.0f;

    for (int i = 1; i <= 2; ++i)
    {
        float yJMain = y - espacoLatMain * i + larguraJanela * 0.5f;
        desenhaJanela3D(x, yJMain, x, yJMain - larguraJanela, zBaseJanela, alturaJanela, -1.0f, 0.0f);
        desenhaJanela3D(x + l, yJMain, x + l, yJMain - larguraJanela, zBaseJanela, alturaJanela, 1.0f, 0.0f);

        float yJWing = (y - p + 0.1f) - espacoLatWing * i + larguraJanela * 0.5f;
        desenhaJanela3D(x, yJWing, x, yJWing - larguraJanela, zBaseJanela, alturaJanela, -1.0f, 0.0f);
        desenhaJanela3D(x + l, yJWing, x + l, yJWing - larguraJanela, zBaseJanela, alturaJanela, 1.0f, 0.0f);
    }
}

#endif // DESENHA_CASARAO_JANELAS_H
