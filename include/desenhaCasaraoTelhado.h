#ifndef DESENHA_CASARAO_TELHADO_H
#define DESENHA_CASARAO_TELHADO_H

#include <cmath>
#include "dependencias.h"
#include "prediosComuns.h"
#include "tanqueJogador.h"

inline void desenhaTelhadosECasarao(
    float x,
    float y,
    float l,
    float p,
    float h,
    float hTelhado,
    float wWing,
    float pWing,
    float hWing,
    float hTWing,
    float bR,
    float bG,
    float bB
) {
    const float beiral = 0.45f;
    const float meioY = y - p * 0.5f;

    const float axE = x;
    const float ayE = y - p + 0.1f;
    const float meioXEsq = axE + wWing * 0.5f;

    const float axD = x + l - wWing;
    const float ayD = y - p + 0.1f;
    const float meioXDir = axD + wWing * 0.5f;

    // 1. Telhas com beiral correto
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[17]);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    // Telhado escurecido: era glColor3f(1,1,1), luz de meio-dia batendo em cheio.
    // Agora fica quase silhueta, só um leve relevo contra o céu carmesim.
    glColor3f(0.24f, 0.22f, 0.22f);

    glBegin(GL_QUADS);
        const float repPrincipalX = 3.0f;
        const float repPrincipalY = 1.5f;

        glTexCoord2f(0.0f, 0.0f); glVertex3f(x - beiral, y + beiral, h);
        glTexCoord2f(repPrincipalX, 0.0f); glVertex3f(x + l + beiral, y + beiral, h);
        glTexCoord2f(repPrincipalX, repPrincipalY); glVertex3f(x + l + beiral, meioY, h + hTelhado);
        glTexCoord2f(0.0f, repPrincipalY); glVertex3f(x - beiral, meioY, h + hTelhado);

        glTexCoord2f(0.0f, 0.0f); glVertex3f(x - beiral, y - p - beiral, h);
        glTexCoord2f(repPrincipalX, 0.0f); glVertex3f(x + l + beiral, y - p - beiral, h);
        glTexCoord2f(repPrincipalX, repPrincipalY); glVertex3f(x + l + beiral, meioY, h + hTelhado);
        glTexCoord2f(0.0f, repPrincipalY); glVertex3f(x - beiral, meioY, h + hTelhado);

        const float repWingY = 2.5f;
        const float repWingX = 1.0f;

        glTexCoord2f(0.0f, 0.0f); glVertex3f(axE - beiral, ayE + beiral, hWing);
        glTexCoord2f(repWingY, 0.0f); glVertex3f(axE - beiral, ayE - pWing - beiral, hWing);
        glTexCoord2f(repWingY, repWingX); glVertex3f(meioXEsq, ayE - pWing - beiral, hWing + hTWing);
        glTexCoord2f(0.0f, repWingX); glVertex3f(meioXEsq, ayE + beiral, hWing + hTWing);

        glTexCoord2f(0.0f, 0.0f); glVertex3f(axE + wWing + beiral, ayE + beiral, hWing);
        glTexCoord2f(repWingY, 0.0f); glVertex3f(axE + wWing + beiral, ayE - pWing - beiral, hWing);
        glTexCoord2f(repWingY, repWingX); glVertex3f(meioXEsq, ayE - pWing - beiral, hWing + hTWing);
        glTexCoord2f(0.0f, repWingX); glVertex3f(meioXEsq, ayE + beiral, hWing + hTWing);

        glTexCoord2f(0.0f, 0.0f); glVertex3f(axD - beiral, ayD + beiral, hWing);
        glTexCoord2f(repWingY, 0.0f); glVertex3f(axD - beiral, ayD - pWing - beiral, hWing);
        glTexCoord2f(repWingY, repWingX); glVertex3f(meioXDir, ayD - pWing - beiral, hWing + hTWing);
        glTexCoord2f(0.0f, repWingX); glVertex3f(meioXDir, ayD + beiral, hWing + hTWing);

        glTexCoord2f(0.0f, 0.0f); glVertex3f(axD + wWing + beiral, ayD + beiral, hWing);
        glTexCoord2f(repWingY, 0.0f); glVertex3f(axD + wWing + beiral, ayD - pWing - beiral, hWing);
        glTexCoord2f(repWingY, repWingX); glVertex3f(meioXDir, ayD - pWing - beiral, hWing + hTWing);
        glTexCoord2f(0.0f, repWingX); glVertex3f(meioXDir, ayD + beiral, hWing + hTWing);
    glEnd();

    // 2. Empenas com cimento
    glBindTexture(GL_TEXTURE_2D, id_texturas[6]);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    // Empenas noturnas, mergulhadas na escuridão
    glColor3f(bR * 0.15f, bG * 0.15f, bB * 0.17f); // <--- Correção: fator de escurecimento noturno agressivo (15%)

    glBegin(GL_TRIANGLES);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x, y, h);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x, y - p, h);
        glTexCoord2f(0.5f, 1.0f); glVertex3f(x, meioY, h + hTelhado);

        glTexCoord2f(0.0f, 0.0f); glVertex3f(x + l, y - p, h);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x + l, y, h);
        glTexCoord2f(0.5f, 1.0f); glVertex3f(x + l, meioY, h + hTelhado);

        glTexCoord2f(0.0f, 0.0f); glVertex3f(axE, ayE - pWing, hWing);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(axE + wWing, ayE - pWing, hWing);
        glTexCoord2f(0.5f, 1.0f); glVertex3f(meioXEsq, ayE - pWing, hWing + hTWing);

        glTexCoord2f(0.0f, 0.0f); glVertex3f(axD, ayD - pWing, hWing);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(axD + wWing, ayD - pWing, hWing);
        glTexCoord2f(0.5f, 1.0f); glVertex3f(meioXDir, ayD - pWing, hWing + hTWing);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

inline void desenhaChamineCasarao(float x, float l, float meioY, float p, float h, float hTelhado) {
    glDisable(GL_TEXTURE_2D);
    
    float chx = x + l * 0.78f, chy = meioY + p * 0.15f;
    
    // Chaminé escurecida junto com o resto da atmosfera
    glColor3f(0.19f, 0.12f, 0.11f);
    glBegin(GL_QUADS);
        float cw = 0.45f, ch_alt = 1.3f;
        glVertex3f(chx, chy, h + hTelhado * 0.35f); glVertex3f(chx + cw, chy, h + hTelhado * 0.35f); glVertex3f(chx + cw, chy, h + hTelhado * 0.35f + ch_alt); glVertex3f(chx, chy, h + hTelhado * 0.35f + ch_alt);
        glVertex3f(chx, chy - cw, h + hTelhado * 0.35f); glVertex3f(chx + cw, chy - cw, h + hTelhado * 0.35f); glVertex3f(chx + cw, chy - cw, h + hTelhado * 0.35f + ch_alt); glVertex3f(chx, chy - cw, h + hTelhado * 0.35f + ch_alt);
        glVertex3f(chx, chy, h + hTelhado * 0.35f); glVertex3f(chx, chy - cw, h + hTelhado * 0.35f); glVertex3f(chx, chy - cw, h + hTelhado * 0.35f + ch_alt); glVertex3f(chx, chy, h + hTelhado * 0.35f + ch_alt);
        glVertex3f(chx + cw, chy, h + hTelhado * 0.35f); glVertex3f(chx + cw, chy - cw, h + hTelhado * 0.35f); glVertex3f(chx + cw, chy - cw, h + hTelhado * 0.35f + ch_alt); glVertex3f(chx + cw, chy, h + hTelhado * 0.35f + ch_alt);
    glEnd();
    
    glColor3f(0.11f, 0.07f, 0.07f); 
    glBegin(GL_QUADS);
        glVertex3f(chx, chy, h + hTelhado * 0.35f + ch_alt); glVertex3f(chx + cw, chy, h + hTelhado * 0.35f + ch_alt); glVertex3f(chx + cw, chy - cw, h + hTelhado * 0.35f + ch_alt); glVertex3f(chx, chy - cw, h + hTelhado * 0.35f + ch_alt);
    glEnd();
}

#endif // DESENHA_CASARAO_TELHADO_H
